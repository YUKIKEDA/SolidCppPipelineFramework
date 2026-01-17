#pragma once

#include <IPipelineStep.h>
#include <LinearRegressionResult.h>
#include <CsvResultWriterConfig.h>

class CsvResultWriter : public IPipelineStep<LinearRegressionResult, void>
{
  CsvResultWriterConfig config_;

public:
  explicit CsvResultWriter(CsvResultWriterConfig config);

  void execute(const LinearRegressionResult &result) override;
};
