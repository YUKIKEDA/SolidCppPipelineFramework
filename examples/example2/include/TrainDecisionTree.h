#pragma once

#include <IPipelineStep.h>
#include <DecisionTreeConfig.h>
#include <Array2D.h>
#include <DecisionTreeModel.h>
#include <memory>
#include <vector>
#include <tuple>

/**
 * @brief 決定木の学習ステップ
 */
class TrainDecisionTree : public IPipelineStep<Array2D, DecisionTreeModel>
{
  DecisionTreeConfig config_;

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
  std::unique_ptr<DecisionTreeModel::TreeNode> buildTree(
      const Array2D &data,
      const std::vector<size_t> &indices,
      size_t depth,
      size_t numFeatures) const;

public:
  explicit TrainDecisionTree(DecisionTreeConfig config);

  DecisionTreeModel execute(const Array2D &data) override;
};
