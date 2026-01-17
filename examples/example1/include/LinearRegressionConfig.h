#pragma once

/**
 * @brief 線形回帰の設定を保持する構造体
 */
struct LinearRegressionConfig
{
  double learningRate;  ///< 学習率（デフォルト: 0.01）
  size_t maxIterations; ///< 最大反復回数（デフォルト: 1000）
  double tolerance;     ///< 収束判定の許容誤差（デフォルト: 1e-6）

  /**
   * @brief デフォルトコンストラクタ
   */
  LinearRegressionConfig()
      : learningRate(0.01), maxIterations(1000), tolerance(1e-6) {}

  /**
   * @brief コンストラクタ（パラメータ指定）
   * @param lr 学習率
   * @param maxIter 最大反復回数
   * @param tol 許容誤差
   */
  LinearRegressionConfig(double lr, size_t maxIter, double tol)
      : learningRate(lr), maxIterations(maxIter), tolerance(tol) {}
};