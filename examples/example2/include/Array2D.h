#pragma once

#include <vector>

/**
 * @brief 2次元配列を表現する構造体
 *
 * データの正規化後の形式として使用されます。
 * 各行が1つのデータポイント、各列が特徴量を表します。
 */
struct Array2D
{
  std::vector<std::vector<double>> data; ///< 2次元配列データ

  /**
   * @brief コンストラクタ
   */
  Array2D() = default;

  /**
   * @brief コンストラクタ（初期サイズ指定）
   * @param rows 行数
   * @param cols 列数
   */
  Array2D(size_t rows, size_t cols) : data(rows, std::vector<double>(cols, 0.0)) {}

  /**
   * @brief 行数を取得
   * @return 行数
   */
  size_t rows() const { return data.size(); }

  /**
   * @brief 列数を取得
   * @return 列数（空の場合は0）
   */
  size_t cols() const { return data.empty() ? 0 : data[0].size(); }
};
