#pragma once

#include <IPipelineStep.h>
#include <string>
#include <DataSet.h>

class CsvDataSetLoader : public IPipelineStep<std::string, DataSet>
{
public:
  DataSet execute(const std::string &filePath) override;
};
