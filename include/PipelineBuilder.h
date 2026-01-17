#pragma once

#include <functional>
#include <memory>

#include "IPipelineStep.h"
#include "Pipeline.h"

template <typename TCurrentInput, typename TCurrentOutput>
class PipelineBuilder
{
  std::function<TCurrentOutput(const TCurrentInput &)> chain_;

public:
  explicit PipelineBuilder(std::function<TCurrentOutput(const TCurrentInput &)> chain)
      : chain_(std::move(chain)) {}

  template <typename TNextOutput>
  auto addStep(std::shared_ptr<IPipelineStep<TCurrentOutput, TNextOutput>> step)
      -> PipelineBuilder<TCurrentInput, TNextOutput>
  {
    auto currentChain = this->chain_;

    auto nextChain = [currentChain, step](const TCurrentInput &input) -> TNextOutput
    {
      TCurrentOutput intermediate = currentChain(input);
      return step->execute(intermediate);
    };

    return PipelineBuilder<TCurrentInput, TNextOutput>(nextChain);
  }

  auto build() -> std::unique_ptr<Pipeline<TCurrentInput, TCurrentOutput>>
  {
    return std::make_unique<Pipeline<TCurrentInput, TCurrentOutput>>(chain_);
  }
};