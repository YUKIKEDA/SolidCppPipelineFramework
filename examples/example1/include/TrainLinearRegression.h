#pragma once

#include <IPipelineStep.h>
#include <LinearRegressionConfig.h>
#include <Array2D.h>
#include <LinearRegressionModel.h>

/**
 * @brief 線形回帰の学習ステップ
 */
class TrainLinearRegression : public IPipelineStep<Array2D, LinearRegressionModel>
{
  LinearRegressionConfig config_;

public:
  explicit TrainLinearRegression(LinearRegressionConfig config);

  LinearRegressionModel execute(const Array2D &data) override;
};
