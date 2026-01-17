#pragma once

#include <vector>

/**
 * @brief 決定木の結果を保持する構造体
 */
struct DecisionTreeResult
{
  std::vector<int> predictions;    ///< 予測ラベル
  double accuracy;                 ///< 精度（0.0-1.0）
  size_t numClasses;               ///< クラス数
  std::vector<size_t> classCounts; ///< 各クラスのサンプル数

  /**
   * @brief コンストラクタ
   */
  DecisionTreeResult()
      : accuracy(0.0), numClasses(0) {}
};
