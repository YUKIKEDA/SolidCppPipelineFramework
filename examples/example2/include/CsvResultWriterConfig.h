#pragma once

#include <string>

/**
 * @brief CSV結果ライターの設定を保持する構造体
 */
struct CsvResultWriterConfig
{
  std::string outputFile; ///< 出力ファイル名（デフォルト: "regression_result.csv"）

  /**
   * @brief デフォルトコンストラクタ
   */
  CsvResultWriterConfig()
      : outputFile("regression_result.csv") {}

  /**
   * @brief コンストラクタ（ファイル名指定）
   * @param filename 出力ファイル名
   */
  explicit CsvResultWriterConfig(const std::string &filename)
      : outputFile(filename) {}
};
