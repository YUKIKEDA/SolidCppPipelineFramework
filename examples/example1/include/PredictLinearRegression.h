#pragma once

#include <IPipelineStep.h>
#include <LinearRegressionModel.h>
#include <Array2D.h>
#include <LinearRegressionResult.h>

/**
 * @brief 線形回帰の予測ステップ
 */
class PredictLinearRegression : public IPipelineStep<Array2D, LinearRegressionResult>
{
  LinearRegressionModel model_;

public:
  explicit PredictLinearRegression(const LinearRegressionModel &model);

  LinearRegressionResult execute(const Array2D &data) override;
};
