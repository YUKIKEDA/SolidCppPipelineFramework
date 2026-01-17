#pragma once

#include <IPipelineStep.h>
#include <LinearRegressionResult.h>

class CsvResultWriter : public IPipelineStep<LinearRegressionResult, void>
{
public:
  void execute(const LinearRegressionResult &result) override;
};
