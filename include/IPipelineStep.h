#pragma once

/**
 * @brief パイプラインステップのインターフェース
 *
 * パイプライン内で実行される各ステップは、このインターフェースを実装する必要があります。
 * 入力を受け取り、出力を返す処理を定義します。
 *
 * @tparam TInput 入力データの型
 * @tparam TOutput 出力データの型
 */
template <typename TInput, typename TOutput>
class IPipelineStep
{
public:
  /**
   * @brief 仮想デストラクタ
   */
  virtual ~IPipelineStep() = default;

  /**
   * @brief ステップを実行する
   *
   * 入力データを受け取り、処理を実行して出力データを返します。
   *
   * @param input 入力データへの参照
   * @return 処理結果の出力データ
   */
  virtual TOutput execute(const TInput &input) = 0;
};