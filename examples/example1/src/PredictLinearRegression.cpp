#include <PredictLinearRegression.h>
#include <iostream>
#include <cmath>
#include <numeric>
#include <stdexcept>

PredictLinearRegression::PredictLinearRegression(const LinearRegressionModel &model) : model_(model)
{
}

LinearRegressionResult PredictLinearRegression::execute(const Array2D &data)
{
  std::cout << "線形回帰モデルで予測を実行中..." << std::endl;

  LinearRegressionResult result;

  if (data.rows() == 0 || data.cols() == 0)
  {
    throw std::runtime_error("予測に空のデータが提供されました");
  }

  size_t numFeatures = data.cols() - 1; // 予測データにはターゲット列がない可能性があるが、互換性のため
  size_t numSamples = data.rows();

  if (numFeatures != model_.coefficients.size())
  {
    throw std::runtime_error("予測データの特徴量数がモデルと一致しません");
  }

  // 予測値を計算
  result.predictions.resize(numSamples);
  for (size_t i = 0; i < numSamples; ++i)
  {
    double pred = model_.intercept;
    for (size_t j = 0; j < numFeatures; ++j)
    {
      pred += model_.coefficients[j] * data.data[i][j];
    }
    result.predictions[i] = pred;
  }

  // モデル情報を結果にコピー
  result.coefficients = model_.coefficients;
  result.intercept = model_.intercept;

  // ターゲット値がある場合（最後の列）、評価指標を計算
  if (data.cols() > numFeatures)
  {
    std::vector<double> targets(numSamples);
    for (size_t i = 0; i < numSamples; ++i)
    {
      targets[i] = data.data[i][numFeatures];
    }

    // MSEを計算
    double sumSquaredError = 0.0;
    for (size_t i = 0; i < numSamples; ++i)
    {
      double error = result.predictions[i] - targets[i];
      sumSquaredError += error * error;
    }
    result.mse = sumSquaredError / numSamples;

    // R²を計算
    double meanTarget = std::accumulate(targets.begin(), targets.end(), 0.0) / numSamples;
    double totalSumSquares = 0.0;
    for (size_t i = 0; i < numSamples; ++i)
    {
      double diff = targets[i] - meanTarget;
      totalSumSquares += diff * diff;
    }

    if (totalSumSquares > 0.0)
    {
      result.rSquared = 1.0 - (sumSquaredError / totalSumSquares);
    }
    else
    {
      result.rSquared = 0.0;
    }

    std::cout << "  MSE: " << result.mse << std::endl;
    std::cout << "  R2Score: " << result.rSquared << std::endl;
  }

  std::cout << "  予測サンプル数: " << numSamples << std::endl;

  return result;
}
