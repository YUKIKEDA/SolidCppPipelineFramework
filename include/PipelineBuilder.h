#pragma once

#include <functional>
#include <memory>
#include <type_traits>

#include "IPipelineStep.h"
#include "Pipeline.h"

template <typename TCurrentInput, typename TCurrentOutput>
class PipelineBuilder
{
  std::function<TCurrentOutput(const TCurrentInput &)> chain_;

public:
  explicit PipelineBuilder(std::function<TCurrentOutput(const TCurrentInput &)> chain)
      : chain_(std::move(chain)) {}

  // 明示的な型指定のみをサポート: addStep<TInput, TOutput>(step) の形式で使用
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

  auto build() -> std::unique_ptr<Pipeline<TCurrentInput, TCurrentOutput>>
  {
    return std::make_unique<Pipeline<TCurrentInput, TCurrentOutput>>(chain_);
  }
};