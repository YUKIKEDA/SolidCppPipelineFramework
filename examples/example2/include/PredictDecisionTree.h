#pragma once

#include <IPipelineStep.h>
#include <DecisionTreeModel.h>
#include <Array2D.h>
#include <DecisionTreeResult.h>

/**
 * @brief 決定木の予測ステップ
 */
class PredictDecisionTree : public IPipelineStep<Array2D, DecisionTreeResult>
{
  DecisionTreeModel model_;

  /**
   * @brief 単一サンプルを予測
   */
  int predictSample(const DecisionTreeModel::TreeNode *node, const std::vector<double> &sample) const;

public:
  explicit PredictDecisionTree(DecisionTreeModel &&model);

  DecisionTreeResult execute(const Array2D &data) override;
};
