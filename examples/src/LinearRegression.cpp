#include <LinearRegression.h>
#include <iostream>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <stdexcept>

LinearRegression::LinearRegression(LinearRegressionConfig config) : config_(config)
{
}

LinearRegressionResult LinearRegression::execute(const Array2D &data)
{
  std::cout << "Running linear regression" << std::endl;
  std::cout << "  Learning rate: " << config_.learningRate << std::endl;
  std::cout << "  Max iterations: " << config_.maxIterations << std::endl;

  LinearRegressionResult result;

  if (data.rows() == 0 || data.cols() == 0)
  {
    throw std::runtime_error("Empty data provided to linear regression");
  }

  // 簡略化のため、最後の列をターゲットとして扱う
  // 実際の実装では、ターゲットは別途提供されるべき
  size_t numFeatures = data.cols() - 1;
  size_t numSamples = data.rows();

  if (numFeatures == 0)
  {
    throw std::runtime_error("No features in data");
  }

  // 係数を初期化（0で初期化）
  result.coefficients.resize(numFeatures, 0.0);
  result.intercept = 0.0;

  // ターゲット値を抽出（最後の列）
  std::vector<double> targets(numSamples);
  for (size_t i = 0; i < numSamples; ++i)
  {
    targets[i] = data.data[i][numFeatures];
  }

  // 勾配降下法で線形回帰を実行
  for (size_t iter = 0; iter < config_.maxIterations; ++iter)
  {
    // 予測値を計算
    std::vector<double> predictions(numSamples);
    for (size_t i = 0; i < numSamples; ++i)
    {
      double pred = result.intercept;
      for (size_t j = 0; j < numFeatures; ++j)
      {
        pred += result.coefficients[j] * data.data[i][j];
      }
      predictions[i] = pred;
    }

    // 勾配を計算
    double interceptGradient = 0.0;
    std::vector<double> coefficientGradients(numFeatures, 0.0);

    for (size_t i = 0; i < numSamples; ++i)
    {
      double error = predictions[i] - targets[i];
      interceptGradient += error;

      for (size_t j = 0; j < numFeatures; ++j)
      {
        coefficientGradients[j] += error * data.data[i][j];
      }
    }

    // 平均勾配を計算
    interceptGradient /= numSamples;
    for (size_t j = 0; j < numFeatures; ++j)
    {
      coefficientGradients[j] /= numSamples;
    }

    // パラメータを更新
    result.intercept -= config_.learningRate * interceptGradient;
    for (size_t j = 0; j < numFeatures; ++j)
    {
      result.coefficients[j] -= config_.learningRate * coefficientGradients[j];
    }

    // 収束判定（簡略版）
    double gradientNorm = interceptGradient * interceptGradient;
    for (size_t j = 0; j < numFeatures; ++j)
    {
      gradientNorm += coefficientGradients[j] * coefficientGradients[j];
    }
    gradientNorm = std::sqrt(gradientNorm);

    if (gradientNorm < config_.tolerance)
    {
      std::cout << "  Converged after " << (iter + 1) << " iterations" << std::endl;
      break;
    }
  }

  // 最終予測値を計算
  result.predictions.resize(numSamples);
  for (size_t i = 0; i < numSamples; ++i)
  {
    double pred = result.intercept;
    for (size_t j = 0; j < numFeatures; ++j)
    {
      pred += result.coefficients[j] * data.data[i][j];
    }
    result.predictions[i] = pred;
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
  std::cout << "  Intercept: " << result.intercept << std::endl;
  std::cout << "  Coefficients: ";
  for (size_t i = 0; i < result.coefficients.size(); ++i)
  {
    std::cout << result.coefficients[i];
    if (i < result.coefficients.size() - 1)
      std::cout << ", ";
  }
  std::cout << std::endl;

  return result;
}