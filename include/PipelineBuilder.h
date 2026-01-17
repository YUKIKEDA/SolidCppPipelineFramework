#pragma once

#include <functional>
#include <memory>
#include <type_traits>

#include "IPipelineStep.h"
#include "Pipeline.h"

/**
 * @brief パイプラインビルダークラス
 *
 * パイプラインを段階的に構築するためのビルダークラスです。
 * チェーンメソッドパターンを使用して、複数のステップを順番に追加し、
 * 最終的にPipelineオブジェクトを生成します。
 *
 * @tparam TCurrentInput 現在のパイプラインへの入力データの型
 * @tparam TCurrentOutput 現在のパイプラインからの出力データの型
 */
template <typename TCurrentInput, typename TCurrentOutput>
class PipelineBuilder
{
  std::function<TCurrentOutput(const TCurrentInput &)> chain_; ///< 現在のチェーン処理関数

public:
  /**
   * @brief コンストラクタ
   *
   * @param chain 初期のチェーン処理関数
   */
  explicit PipelineBuilder(std::function<TCurrentOutput(const TCurrentInput &)> chain)
      : chain_(std::move(chain)) {}

  /**
   * @brief パイプラインに新しいステップを追加する
   *
   * 現在のパイプラインの出力を入力として受け取るステップを追加します。
   * 型安全性を保証するため、ステップの入力型は現在の出力型と一致している必要があります。
   *
   * @tparam TInput 追加するステップの入力型（TCurrentOutputと一致する必要がある）
   * @tparam TOutput 追加するステップの出力型
   * @tparam TStep ステップの実装クラスの型（IPipelineStep<TInput, TOutput>の派生クラス）
   * @param step 追加するステップへのshared_ptr
   * @return 新しい出力型を持つPipelineBuilderオブジェクト
   */
  template <typename TInput, typename TOutput, typename TStep>
  auto addStep(std::shared_ptr<TStep> step)
      -> std::enable_if_t<
          std::is_same_v<TInput, TCurrentOutput> &&
              std::is_base_of_v<IPipelineStep<TInput, TOutput>, TStep>,
          PipelineBuilder<TCurrentInput, TOutput>>
  {
    auto stepPtr = std::static_pointer_cast<IPipelineStep<TInput, TOutput>>(step);
    auto currentChain = this->chain_;

    auto nextChain = [currentChain, stepPtr](const TCurrentInput &input) -> TOutput
    {
      TCurrentOutput intermediate = currentChain(input);
      return stepPtr->execute(intermediate);
    };

    return PipelineBuilder<TCurrentInput, TOutput>(nextChain);
  }

  /**
   * @brief パイプラインを構築してPipelineオブジェクトを生成する
   *
   * これまでに追加されたすべてのステップを含むPipelineオブジェクトを生成します。
   *
   * @return 構築されたPipelineオブジェクトへのunique_ptr
   */
  auto build() -> std::unique_ptr<Pipeline<TCurrentInput, TCurrentOutput>>
  {
    return std::make_unique<Pipeline<TCurrentInput, TCurrentOutput>>(chain_);
  }
};