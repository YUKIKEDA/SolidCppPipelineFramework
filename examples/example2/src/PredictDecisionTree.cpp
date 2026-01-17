#include <PredictDecisionTree.h>
#include <iostream>
#include <map>
#include <stdexcept>

PredictDecisionTree::PredictDecisionTree(DecisionTreeModel &&model) : model_(std::move(model))
{
}

int PredictDecisionTree::predictSample(const DecisionTreeModel::TreeNode *node, const std::vector<double> &sample) const
{
  if (node->isLeaf)
  {
    return node->predictedClass;
  }

  if (sample[node->featureIndex] <= node->threshold)
  {
    return predictSample(node->left.get(), sample);
  }
  else
  {
    return predictSample(node->right.get(), sample);
  }
}

DecisionTreeResult PredictDecisionTree::execute(const Array2D &data)
{
  std::cout << "決定木モデルで予測を実行中..." << std::endl;

  DecisionTreeResult result;

  if (data.rows() == 0 || data.cols() == 0)
  {
    throw std::runtime_error("予測に空のデータが提供されました");
  }

  size_t numFeatures = data.cols() - 1; // 予測データにはターゲット列がない可能性があるが、互換性のため
  size_t numSamples = data.rows();

  if (model_.root == nullptr)
  {
    throw std::runtime_error("モデルが初期化されていません");
  }

  // 予測を実行
  result.predictions.resize(numSamples);
  size_t targetCol = data.cols() - 1;
  size_t correct = 0;

  // クラス数をカウント
  std::map<int, size_t> classCounts;
  for (size_t i = 0; i < numSamples; ++i)
  {
    // 予測
    std::vector<double> sample(data.data[i].begin(), data.data[i].end() - (data.cols() > numFeatures ? 1 : 0));
    result.predictions[i] = predictSample(model_.root.get(), sample);

    // ターゲット値がある場合（最後の列）、評価指標を計算
    if (data.cols() > numFeatures)
    {
      int trueLabel = static_cast<int>(data.data[i][targetCol]);
      classCounts[trueLabel]++;

      if (result.predictions[i] == trueLabel)
      {
        correct++;
      }
    }
  }

  // ターゲット値がある場合、精度を計算
  if (data.cols() > numFeatures)
  {
    result.accuracy = static_cast<double>(correct) / numSamples;
    result.numClasses = classCounts.size();

    // クラスカウントを保存
    for (const auto &pair : classCounts)
    {
      result.classCounts.push_back(pair.second);
    }

    std::cout << "  精度: " << result.accuracy << std::endl;
    std::cout << "  クラス数: " << result.numClasses << std::endl;
    std::cout << "  正解数: " << correct << " / " << numSamples << std::endl;
  }

  std::cout << "  予測サンプル数: " << numSamples << std::endl;

  return result;
}
