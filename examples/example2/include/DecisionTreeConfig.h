#pragma once

/**
 * @brief 決定木の設定を保持する構造体
 */
struct DecisionTreeConfig
{
  size_t maxDepth;        ///< 最大深度（デフォルト: 10）
  size_t minSamplesSplit; ///< 分割に必要な最小サンプル数（デフォルト: 2）
  size_t minSamplesLeaf;  ///< 葉ノードに必要な最小サンプル数（デフォルト: 1）

  /**
   * @brief デフォルトコンストラクタ
   */
  DecisionTreeConfig()
      : maxDepth(10), minSamplesSplit(2), minSamplesLeaf(1) {}

  /**
   * @brief コンストラクタ（パラメータ指定）
   * @param depth 最大深度
   * @param minSplit 分割に必要な最小サンプル数
   * @param minLeaf 葉ノードに必要な最小サンプル数
   */
  DecisionTreeConfig(size_t depth, size_t minSplit, size_t minLeaf)
      : maxDepth(depth), minSamplesSplit(minSplit), minSamplesLeaf(minLeaf) {}
};
