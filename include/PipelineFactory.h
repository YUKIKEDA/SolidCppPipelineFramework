#pragma once

#include "PipelineBuilder.h"
#include <memory>
#include "IPipelineStep.h"
#include <type_traits>

/**
 * @brief パイプライン構築を開始するためのファクトリクラス
 *
 * パイプラインの構築を開始するための静的メソッドを提供します。
 * 最初のステップを指定してPipelineBuilderを作成し、パイプライン構築の起点とします。
 */
class PipelineFactory
{
public:
  /**
   * @brief パイプライン構築を開始する
   *
   * 最初のステップを指定してPipelineBuilderを作成します。
   * このメソッドはパイプライン構築のエントリーポイントとして使用されます。
   *
   * @tparam TInput パイプラインへの入力データの型
   * @tparam TOutput 最初のステップの出力データの型
   * @tparam TStep 最初のステップの実装クラスの型（IPipelineStep<TInput, TOutput>の派生クラス）
   * @param firstStep 最初のステップへのshared_ptr
   * @return PipelineBuilderオブジェクト（最初のステップが設定済み）
   */
  template <typename TInput, typename TOutput, typename TStep>
  static auto start(std::shared_ptr<TStep> firstStep)
      -> std::enable_if_t<std::is_base_of_v<IPipelineStep<TInput, TOutput>, TStep>, PipelineBuilder<TInput, TOutput>>
  {
    auto stepPtr = std::static_pointer_cast<IPipelineStep<TInput, TOutput>>(firstStep);
    auto initialChain = [stepPtr](const TInput &input) -> TOutput
    {
      return stepPtr->execute(input);
    };

    return PipelineBuilder<TInput, TOutput>(initialChain);
  }
};