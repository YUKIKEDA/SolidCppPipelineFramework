#pragma once

#include <IPipelineStep.h>
#include <DecisionTreeConfig.h>
#include <Array2D.h>
#include <DecisionTreeResult.h>
#include <memory>
#include <vector>
#include <tuple>

/**
 * @brief 決定木分類器
 *
 * 分類問題を解決するための決定木アルゴリズムを実装します。
 * ジニ不純度を使用して最適な分割点を選択します。
 */
class DecisionTree : public IPipelineStep<Array2D, DecisionTreeResult>
{
  DecisionTreeConfig config_;

  /**
   * @brief 決定木のノード構造
   */
  struct TreeNode
  {
    bool isLeaf;                     ///< 葉ノードかどうか
    int predictedClass;              ///< 予測クラス（葉ノードの場合）
    size_t featureIndex;             ///< 分割に使用する特徴量のインデックス（内部ノードの場合）
    double threshold;                ///< 分割の閾値（内部ノードの場合）
    std::unique_ptr<TreeNode> left;  ///< 左の子ノード（閾値以下の場合）
    std::unique_ptr<TreeNode> right; ///< 右の子ノード（閾値より大きい場合）

    TreeNode() : isLeaf(false), predictedClass(-1), featureIndex(0), threshold(0.0) {}
  };

  std::unique_ptr<TreeNode> root_; ///< 決定木のルートノード

  /**
   * @brief ジニ不純度を計算
   */
  double calculateGini(const std::vector<int> &labels) const;

  /**
   * @brief 最適な分割点を見つける
   */
  std::tuple<size_t, double, double> findBestSplit(
      const Array2D &data,
      const std::vector<size_t> &indices,
      size_t numFeatures) const;

  /**
   * @brief 決定木を構築
   */
  std::unique_ptr<TreeNode> buildTree(
      const Array2D &data,
      const std::vector<size_t> &indices,
      size_t depth,
      size_t numFeatures) const;

  /**
   * @brief 単一サンプルを予測
   */
  int predictSample(const TreeNode *node, const std::vector<double> &sample) const;

public:
  explicit DecisionTree(DecisionTreeConfig config);

  DecisionTreeResult execute(const Array2D &data) override;
};
