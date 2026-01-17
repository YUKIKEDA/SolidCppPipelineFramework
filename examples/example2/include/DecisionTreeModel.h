#pragma once

#include <memory>
#include <vector>

/**
 * @brief 決定木モデルを保持する構造体
 */
struct DecisionTreeModel
{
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

  std::unique_ptr<TreeNode> root; ///< 決定木のルートノード

  DecisionTreeModel() : root(nullptr) {}

  // 移動コンストラクタ
  DecisionTreeModel(DecisionTreeModel &&other) noexcept : root(std::move(other.root)) {}

  // 移動代入演算子
  DecisionTreeModel &operator=(DecisionTreeModel &&other) noexcept
  {
    if (this != &other)
    {
      root = std::move(other.root);
    }
    return *this;
  }

  // コピーコンストラクタとコピー代入演算子は削除
  DecisionTreeModel(const DecisionTreeModel &) = delete;
  DecisionTreeModel &operator=(const DecisionTreeModel &) = delete;
};
