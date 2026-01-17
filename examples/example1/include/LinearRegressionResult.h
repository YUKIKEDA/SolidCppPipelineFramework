#pragma once

#include <vector>
#include <string>

/**
 * @brief 線形回帰の結果を保持する構造体
 */
struct LinearRegressionResult
{
  std::vector<double> coefficients; ///< 回帰係数（重み）
  double intercept;                 ///< 切片（バイアス）
  double rSquared;                  ///< 決定係数（R²）
  double mse;                       ///< 平均二乗誤差（MSE）
  std::vector<double> predictions;  ///< 予測値

  /**
   * @brief コンストラクタ
   */
  LinearRegressionResult()
      : intercept(0.0), rSquared(0.0), mse(0.0) {}
};