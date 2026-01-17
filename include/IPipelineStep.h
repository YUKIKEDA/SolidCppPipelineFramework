#pragma once

template <typename TInput, typename TOutput>
class IPipelineStep
{
public:
  virtual ~IPipelineStep() = default;

  virtual TOutput execute(const TInput &input) = 0;
};