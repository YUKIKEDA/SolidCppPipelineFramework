#pragma once

#include "PipelineBuilder.h"
#include <memory>
#include "IPipelineStep.h"

class PipelineFactory
{
public:
  template <typename TInput, typename TOutput>
  static auto start(std::shared_ptr<IPipelineStep<TInput, TOutput>> firstStep)
      -> PipelineBuilder<TInput, TOutput>
  {
    auto initialChain = [firstStep](const TInput &input) -> TOutput
    {
      return firstStep->execute(input);
    };

    return PipelineBuilder<TInput, TOutput>(initialChain);
  }
};