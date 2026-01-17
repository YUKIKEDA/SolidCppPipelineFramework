#pragma once

#include <IPipelineStep.h>
#include <DataSet.h>
#include <Array2D.h>

class DataNormalizer : public IPipelineStep<DataSet, Array2D>
{
public:
  Array2D execute(const DataSet &dataSet) override;
};
