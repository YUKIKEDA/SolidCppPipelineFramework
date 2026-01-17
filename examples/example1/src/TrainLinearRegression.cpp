#include <TrainLinearRegression.h>
#include <iostream>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <stdexcept>

TrainLinearRegression::TrainLinearRegression(LinearRegressionConfig config) : config_(config)
{
}

LinearRegressionModel TrainLinearRegression::execute(const Array2D &data)
{
  std::cout << "線形回帰モデルを学習中..." << std::endl;
  std::cout << "  学習率: " << config_.learningRate << std::endl;
  std::cout << "  最大反復回数: " << config_.maxIterations << std::endl;

  LinearRegressionModel model;

  if (data.rows() == 0 || data.cols() == 0)
  {
    throw std::runtime_error("線形回帰に空のデータが提供されました");
  }

  // 簡略化のため、最後の列をターゲットとして扱う
  size_t numFeatures = data.cols() - 1;
  size_t numSamples = data.rows();

  if (numFeatures == 0)
  {
    throw std::runtime_error("データに特徴量がありません");
  }

  // 係数を初期化（0で初期化）
  model.coefficients.resize(numFeatures, 0.0);
  model.intercept = 0.0;

  // ターゲット値を抽出（最後の列）
  std::vector<double> targets(numSamples);
  for (size_t i = 0; i < numSamples; ++i)
  {
    targets[i] = data.data[i][numFeatures];
  }

  // 勾配降下法で線形回帰を実行
  for (size_t iter = 0; iter < config_.maxIterations; ++iter)
  {
    // 予測値を計算（学習用）
    std::vector<double> predictions(numSamples);
    for (size_t i = 0; i < numSamples; ++i)
    {
      double pred = model.intercept;
      for (size_t j = 0; j < numFeatures; ++j)
      {
        pred += model.coefficients[j] * data.data[i][j];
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
    model.intercept -= config_.learningRate * interceptGradient;
    for (size_t j = 0; j < numFeatures; ++j)
    {
      model.coefficients[j] -= config_.learningRate * coefficientGradients[j];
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
      std::cout << "  " << (iter + 1) << "回の反復で収束しました" << std::endl;
      break;
    }
  }

  std::cout << "  切片: " << model.intercept << std::endl;
  std::cout << "  係数: ";
  for (size_t i = 0; i < model.coefficients.size(); ++i)
  {
    std::cout << model.coefficients[i];
    if (i < model.coefficients.size() - 1)
      std::cout << ", ";
  }
  std::cout << std::endl;

  return model;
}
