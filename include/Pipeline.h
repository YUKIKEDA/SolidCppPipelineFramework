#pragma once

#include <functional>

/**
 * @brief パイプラインクラス
 *
 * 複数のステップを連結して構成されるパイプラインを表現します。
 * 入力データを受け取り、連結されたステップを通して処理を実行し、出力データを返します。
 *
 * @tparam TInput パイプラインへの入力データの型
 * @tparam TOutput パイプラインからの出力データの型
 */
template <typename TInput, typename TOutput>
class Pipeline
{
public:
  /**
   * @brief パイプラインの処理を実行する関数型
   */
  using ProcessFunction = std::function<TOutput(const TInput &)>;

private:
  ProcessFunction process_; ///< 内部で使用される処理関数

public:
  /**
   * @brief コンストラクタ
   *
   * @param process パイプラインの処理を実行する関数
   */
  explicit Pipeline(ProcessFunction process) : process_(std::move(process)) {}

  /**
   * @brief パイプラインを実行する
   *
   * 入力データを受け取り、パイプラインを通して処理を実行し、結果を返します。
   *
   * @param input 入力データへの参照
   * @return 処理結果の出力データ
   */
  TOutput run(const TInput &input) const
  {
    return process_(input);
  }
};
