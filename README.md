# Solid C++ Pipeline Framework

**Solid C++ Pipeline Framework** は、機械学習ソルバーや数値計算パイプラインを構築するための、堅牢で保守性の高いC++ヘッダーオンリーフレームワークです。

手続き的な実装による「スパゲッティコード」を排除し、コンパイル時の型安全性と、Strategyパターンによる柔軟な拡張性を両立させることを目的として設計されています。

---

## 1. 背景と目的 (Background & Objective)

### 背景
機械学習やソルバー開発の現場では、試行錯誤の過程でコードが複雑化しがちです。
*   入力形式や前処理の変更に伴う、大量の `if-else` 分岐。
*   パラメータとロジックの混在による、保守性の低下。
*   誤った順序で関数を呼び出すことによる、実行時エラー。

### 目的
本フレームワークは、**「実験コード」ではなく「提供用アプリケーション」** としての品質を担保するために開発されました。
*   **Solid (堅牢):** 不正なパイプライン接続をコンパイルエラーとして検出する。
*   **Maintainable (保守性):** 各工程（ロード、計算、後処理）を疎結合にし、単体テストと交換を容易にする。
*   **Performance (性能):** 仮想関数とテンプレートを活用し、オーバーヘッドを最小限に抑える。

---

## 2. アーキテクチャ (Architecture)

本フレームワークは、以下のデザインパターンを組み合わせて設計されています。

1.  **Type-Safe Builder Pattern**
    *   テンプレートメタプログラミングにより、パイプラインのステップ間の型整合性（Type Contract）をコンパイル時に検証します。
    *   例: `Loader (Out: Matrix)` の後に `Solver (In: Matrix)` は接続できますが、`ImageProcessor` は接続できません。
2.  **Strategy Pattern**
    *   全ての処理ステップは `IPipelineStep<In, Out>` インターフェースを実装します。これにより、メインロジックを変更することなく、アルゴリズム（CSV版/DB版、CPU版/GPU版など）を差し替え可能です。
3.  **Dependency Injection (DI)**
    *   「アルゴリズムの構成（Code）」と「パラメータ（Config）」を完全分離します。設定値はコンストラクタ経由で注入されます。

### 概念図

```mermaid
graph LR
    Config[Configuration] -->|Inject| Loader
    Config -->|Inject| Solver
    
    subgraph Pipeline Construction
    Loader[Loader Impl] -->|start| Factory[PipelineFactory]
    Factory -->|returns| Builder[PipelineBuilder]
    Solver[Solver Impl] -->|addStep| Builder
    Builder -->|build| Pipeline
    end
    
    Input[Input Data] --> Pipeline --> Result[Output Result]
```

---

## 3. 仕様と要件 (Specifications)

### システム要件
*   **言語:** C++14 以上 (C++17 推奨)
*   **依存:** 標準ライブラリのみ (`std::vector`, `std::function`, `std::memory` 等)

### 主要コンポーネント
| コンポーネント | 役割 |
| :--- | :--- |
| **IPipelineStep&lt;In, Out&gt;** | 全ての処理モジュールの基底インターフェース。`execute`メソッドを持つ。 |
| **PipelineBuilder** | ステップをメソッドチェーンで接続する。型不一致を検知する。 |
| **Pipeline** | 構築された処理フローを実行するイミュータブルなオブジェクト。 |
| **PipelineFactory** | パイプライン構築を開始するためのファクトリクラス。 |

---

## 4. 実装例 (Usage Example)

### Step 1: データ型とインターフェースの実装

```cpp
// DTO: パイプラインを流れるデータ
struct Matrix { std::vector<double> data; };
struct Result { double score; };

// 設定値
struct SolverConfig { int maxIter; };

// Loaderの実装
class MyLoader : public IPipelineStep<std::string, Matrix> {
public:
    Matrix execute(const std::string& path) override {
        // ... load logic ...
        return Matrix{{0.1, 0.2}};
    }
};

// Solverの実装
class MySolver : public IPipelineStep<Matrix, Result> {
    SolverConfig cfg_;
public:
    explicit MySolver(const SolverConfig& cfg) : cfg_(cfg) {}
    
    Result execute(const Matrix& input) override {
        // ... solve logic ...
        return Result{0.99};
    }
};
```

### Step 2: パイプラインの構築と実行

```cpp
int main() {
    // 1. 設定のロード
    SolverConfig config{1000};

    // 2. コンポーネントの生成 (DI)
    auto loader = std::make_shared<MyLoader>();
    auto solver = std::make_shared<MySolver>(config);

    // 3. パイプライン構築 (Type-Safe Building)
    // Loaderの出力(Matrix)とSolverの入力(Matrix)が一致するためビルド成功
    auto pipeline = PipelineFactory::start<std::string, Matrix>(loader)
                                    .addStep<Matrix, Result>(solver)
                                    .build();

    // 4. 実行
    Result res = pipeline->run("data.csv");
}
```

### 実際の使用例

プロジェクトには2つの実装例が含まれています：

*   **example1**: 線形回帰モデルの学習と予測パイプライン
*   **example2**: 決定木モデルの学習と予測パイプライン

各例では、CSVデータのロード、データ正規化、モデル学習/予測、結果の書き込みをパイプラインとして実装しています。

---

## 5. 設計判断とトレードオフ (Design Decisions)

### Q1. なぜ手続き型ではなく、クラスベースなのか？
*   **理由:** 大規模なソルバー開発において、インターフェースの統一と依存関係の分離が不可欠だからです。クラスベースにすることで、開発者が勝手にAPI仕様を変えることを防ぎ、テスト容易性を向上させています。

### Q2. なぜテンプレート（ジェネリクス）を使うのか？
*   **理由:** 実行時エラー（クラッシュ）を防ぐためです。`std::any` や `void*` を使うと柔軟性は上がりますが、型不一致によるバグが実行するまで判明しません。本フレームワークは「アプリケーションとしての品質」を最優先し、コンパイル時の厳格なチェックを採用しました。

### Q3. 将来的な拡張性は？
*   **強み:** 新しいアルゴリズムの追加や実装の差し替えは、既存コードを修正せずに行えます（Open-Closed Principle）。パイプラインを流れるデータ型（DTO）を変更する場合も、型システムによりコンパイル時に整合性が検証されます。

---

## 6. ベストプラクティス (Best Practices)

1.  **ステートレスな実装:**
    *   `IPipelineStep` の実装クラスは、メンバ変数に「処理中のデータ」を持たせないでください。メンバ変数は「設定（Config）」のみに限定することで、スレッドセーフになり、並列処理が容易になります。
2.  **ConfigとLogicの分離:**
    *   ハードコーディングされた閾値は避け、必ず `Config` 構造体を通じて注入してください。

---

## 7. ビルド方法 (Building)

### CMakeを使用したビルド

```bash
# ビルドディレクトリの作成
mkdir build
cd build

# CMakeの設定（CMakePresets.jsonが利用可能な場合）
cmake --preset default

# または通常のCMake設定
cmake ..

# ビルド
cmake --build .

# 例の実行
./examples/example1/example1
./examples/example2/example2
```

---

## 8. ライセンス (License)

(プロジェクトのライセンスをここに記載。例: MIT License, Proprietary, etc.)
