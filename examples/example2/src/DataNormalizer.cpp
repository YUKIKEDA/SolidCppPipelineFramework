#include <DataNormalizer.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <limits>

Array2D DataNormalizer::execute(const DataSet &dataSet)
{
  std::cout << "Normalizing data" << std::endl;

  if (dataSet.size() == 0)
  {
    return Array2D();
  }

  size_t numFeatures = dataSet.numFeatures();
  // 特徴量 + ターゲットを含めるため、列数は numFeatures + 1
  Array2D normalized(dataSet.size(), numFeatures + 1);

  // 各特徴量について正規化（Z-score正規化）
  for (size_t col = 0; col < numFeatures; ++col)
  {
    // 平均と標準偏差を計算
    double sum = 0.0;
    double sumSquared = 0.0;

    for (size_t row = 0; row < dataSet.size(); ++row)
    {
      double value = dataSet.features[row][col];
      sum += value;
      sumSquared += value * value;
    }

    double mean = sum / dataSet.size();
    double variance = (sumSquared / dataSet.size()) - (mean * mean);
    double stdDev = std::sqrt(variance);

    // 標準偏差が0の場合は正規化をスキップ
    if (stdDev < std::numeric_limits<double>::epsilon())
    {
      for (size_t row = 0; row < dataSet.size(); ++row)
      {
        normalized.data[row][col] = 0.0;
      }
    }
    else
    {
      // Z-score正規化: (x - mean) / stdDev
      for (size_t row = 0; row < dataSet.size(); ++row)
      {
        normalized.data[row][col] = (dataSet.features[row][col] - mean) / stdDev;
      }
    }
  }

  // ターゲット値を最後の列に追加（正規化しない）
  for (size_t row = 0; row < dataSet.size(); ++row)
  {
    normalized.data[row][numFeatures] = dataSet.targets[row];
  }

  std::cout << "Normalized " << normalized.rows() << " samples with " << numFeatures << " features (+ 1 target)" << std::endl;

  return normalized;
}
