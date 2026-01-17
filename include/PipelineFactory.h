#pragma once

#include "PipelineBuilder.h"
#include <memory>
#include "IPipelineStep.h"
#include <type_traits>

class PipelineFactory
{
public:
  // 明示的な型指定のみをサポート: start<TInput, TOutput>(step) の形式で使用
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