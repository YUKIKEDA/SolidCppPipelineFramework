#pragma once

#include <IPipelineStep.h>
#include <DecisionTreeResult.h>
#include <CsvResultWriterConfig.h>

class DecisionTreeResultWriter : public IPipelineStep<DecisionTreeResult, void>
{
  CsvResultWriterConfig config_;

public:
  explicit DecisionTreeResultWriter(CsvResultWriterConfig config);

  void execute(const DecisionTreeResult &result) override;
};
