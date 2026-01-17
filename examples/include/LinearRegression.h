#pragma once

#include <IPipelineStep.h>
#include <LinearRegressionConfig.h>
#include <Array2D.h>
#include <LinearRegressionResult.h>

class LinearRegression : public IPipelineStep<Array2D, LinearRegressionResult>
{
  LinearRegressionConfig config_;

public:
  explicit LinearRegression(LinearRegressionConfig config);

  LinearRegressionResult execute(const Array2D &data) override;
};
