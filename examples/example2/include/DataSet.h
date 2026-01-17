#pragma once

#include <vector>
#include <string>

/**
 * @brief データセットを表現する構造体
 *
 * CSVファイルから読み込まれた生データを保持します。
 * 特徴量（X）とターゲット（y）を含みます。
 */
struct DataSet
{
  std::vector<std::vector<double>> features; ///< 特徴量データ（各行が1つのサンプル）
  std::vector<double> targets;               ///< ターゲット値（各要素が対応するサンプルの目標値）
  std::vector<std::string> featureNames;     ///< 特徴量の名前（オプション）

  /**
   * @brief コンストラクタ
   */
  DataSet() = default;

  /**
   * @brief サンプル数を取得
   * @return サンプル数
   */
  size_t size() const { return features.size(); }

  /**
   * @brief 特徴量の数を取得
   * @return 特徴量の数（空の場合は0）
   */
  size_t numFeatures() const { return features.empty() ? 0 : features[0].size(); }
};
