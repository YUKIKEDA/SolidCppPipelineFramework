#pragma once

#include <functional>

template <typename TInput, typename TOutput>
class Pipeline
{
public:
  using ProcessFunction = std::function<TOutput(const TInput &)>;

private:
  ProcessFunction process_;

public:
  explicit Pipeline(ProcessFunction process) : process_(std::move(process)) {}

  TOutput run(const TInput &input) const
  {
    return process_(input);
  }
};
