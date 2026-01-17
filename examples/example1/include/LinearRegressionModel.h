#pragma once

#include <vector>

/**
 * @brief 線形回帰モデルを保持する構造体
 */
struct LinearRegressionModel
{
  std::vector<double> coefficients; ///< 回帰係数（重み）
  double intercept;                 ///< 切片（バイアス）

  /**
   * @brief コンストラクタ
   */
  LinearRegressionModel() : intercept(0.0) {}
};
