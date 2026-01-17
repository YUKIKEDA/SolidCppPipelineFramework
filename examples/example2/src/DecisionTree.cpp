#include <DecisionTree.h>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <numeric>
#include <tuple>
#include <memory>

DecisionTree::DecisionTree(DecisionTreeConfig config) : config_(config)
{
}

double DecisionTree::calculateGini(const std::vector<int> &labels) const
{
  if (labels.empty())
  {
    return 1.0;
  }

  // 各クラスの出現回数をカウント
  std::map<int, size_t> classCounts;
  for (int label : labels)
  {
    classCounts[label]++;
  }

  // ジニ不純度を計算: 1 - Σ(p_i)^2
  double gini = 1.0;
  size_t total = labels.size();
  for (const auto &pair : classCounts)
  {
    double prob = static_cast<double>(pair.second) / total;
    gini -= prob * prob;
  }

  return gini;
}

std::tuple<size_t, double, double> DecisionTree::findBestSplit(
    const Array2D &data,
    const std::vector<size_t> &indices,
    size_t numFeatures) const
{
  size_t bestFeature = 0;
  double bestThreshold = 0.0;
  double bestGiniGain = -1.0;

  // 現在のノードのラベルを取得
  std::vector<int> currentLabels;
  size_t targetCol = data.cols() - 1; // 最後の列がターゲット
  for (size_t idx : indices)
  {
    currentLabels.push_back(static_cast<int>(data.data[idx][targetCol]));
  }
  double parentGini = calculateGini(currentLabels);

  // 各特徴量について最適な分割点を探索
  for (size_t featureIdx = 0; featureIdx < numFeatures; ++featureIdx)
  {
    // この特徴量の値とラベルのペアを作成
    std::vector<std::pair<double, int>> featureLabelPairs;
    for (size_t i = 0; i < indices.size(); ++i)
    {
      size_t idx = indices[i];
      featureLabelPairs.push_back({data.data[idx][featureIdx], currentLabels[i]});
    }

    // 値でソート
    std::sort(featureLabelPairs.begin(), featureLabelPairs.end());

    // 各可能な分割点を試す
    for (size_t i = 1; i < featureLabelPairs.size(); ++i)
    {
      // 同じ値の場合はスキップ
      if (std::abs(featureLabelPairs[i].first - featureLabelPairs[i - 1].first) < 1e-9)
      {
        continue;
      }

      double threshold = (featureLabelPairs[i].first + featureLabelPairs[i - 1].first) / 2.0;

      // 左右の子ノードのラベルを分離
      std::vector<int> leftLabels, rightLabels;
      for (size_t j = 0; j < featureLabelPairs.size(); ++j)
      {
        if (featureLabelPairs[j].first <= threshold)
        {
          leftLabels.push_back(featureLabelPairs[j].second);
        }
        else
        {
          rightLabels.push_back(featureLabelPairs[j].second);
        }
      }

      // ジニ不純度を計算
      double leftGini = calculateGini(leftLabels);
      double rightGini = calculateGini(rightLabels);

      // 重み付き平均ジニ不純度
      double weightedGini = (static_cast<double>(leftLabels.size()) / indices.size()) * leftGini +
                            (static_cast<double>(rightLabels.size()) / indices.size()) * rightGini;

      // ジニ利得を計算
      double giniGain = parentGini - weightedGini;

      if (giniGain > bestGiniGain)
      {
        bestGiniGain = giniGain;
        bestFeature = featureIdx;
        bestThreshold = threshold;
      }
    }
  }

  return std::make_tuple(bestFeature, bestThreshold, bestGiniGain);
}

std::unique_ptr<DecisionTree::TreeNode> DecisionTree::buildTree(
    const Array2D &data,
    const std::vector<size_t> &indices,
    size_t depth,
    size_t numFeatures) const
{
  auto node = std::make_unique<TreeNode>();

  // 現在のノードのラベルを取得
  std::vector<int> labels;
  size_t targetCol = data.cols() - 1;
  for (size_t idx : indices)
  {
    labels.push_back(static_cast<int>(data.data[idx][targetCol]));
  }

  // 終了条件をチェック
  bool allSameClass = std::all_of(labels.begin() + 1, labels.end(),
                                  [&labels](int label)
                                  { return label == labels[0]; });
  bool tooFewSamples = indices.size() < config_.minSamplesSplit;
  bool maxDepthReached = depth >= config_.maxDepth;

  if (allSameClass || tooFewSamples || maxDepthReached)
  {
    // 葉ノードを作成
    node->isLeaf = true;
    // 最頻値を予測クラスとして使用
    std::map<int, size_t> classCounts;
    for (int label : labels)
    {
      classCounts[label]++;
    }
    int mostFrequentClass = labels[0];
    size_t maxCount = classCounts[labels[0]];
    for (const auto &pair : classCounts)
    {
      if (pair.second > maxCount)
      {
        maxCount = pair.second;
        mostFrequentClass = pair.first;
      }
    }
    node->predictedClass = mostFrequentClass;
    return node;
  }

  // 最適な分割点を見つける
  auto [bestFeature, bestThreshold, bestGiniGain] = findBestSplit(data, indices, numFeatures);

  // ジニ利得が十分でない場合は葉ノードにする
  if (bestGiniGain < 1e-9)
  {
    node->isLeaf = true;
    std::map<int, size_t> classCounts;
    for (int label : labels)
    {
      classCounts[label]++;
    }
    int mostFrequentClass = labels[0];
    size_t maxCount = classCounts[labels[0]];
    for (const auto &pair : classCounts)
    {
      if (pair.second > maxCount)
      {
        maxCount = pair.second;
        mostFrequentClass = pair.first;
      }
    }
    node->predictedClass = mostFrequentClass;
    return node;
  }

  // 内部ノードを作成
  node->isLeaf = false;
  node->featureIndex = bestFeature;
  node->threshold = bestThreshold;

  // 左右の子ノードのインデックスを分離
  std::vector<size_t> leftIndices, rightIndices;
  for (size_t idx : indices)
  {
    if (data.data[idx][bestFeature] <= bestThreshold)
    {
      leftIndices.push_back(idx);
    }
    else
    {
      rightIndices.push_back(idx);
    }
  }

  // 最小サンプル数のチェック
  if (leftIndices.size() < config_.minSamplesLeaf || rightIndices.size() < config_.minSamplesLeaf)
  {
    // 葉ノードにする
    node->isLeaf = true;
    std::map<int, size_t> classCounts;
    for (int label : labels)
    {
      classCounts[label]++;
    }
    int mostFrequentClass = labels[0];
    size_t maxCount = classCounts[labels[0]];
    for (const auto &pair : classCounts)
    {
      if (pair.second > maxCount)
      {
        maxCount = pair.second;
        mostFrequentClass = pair.first;
      }
    }
    node->predictedClass = mostFrequentClass;
    return node;
  }

  // 再帰的に子ノードを構築
  node->left = buildTree(data, leftIndices, depth + 1, numFeatures);
  node->right = buildTree(data, rightIndices, depth + 1, numFeatures);

  return node;
}

int DecisionTree::predictSample(const TreeNode *node, const std::vector<double> &sample) const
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

DecisionTreeResult DecisionTree::execute(const Array2D &data)
{
  std::cout << "Running decision tree classification" << std::endl;
  std::cout << "  Max depth: " << config_.maxDepth << std::endl;
  std::cout << "  Min samples split: " << config_.minSamplesSplit << std::endl;
  std::cout << "  Min samples leaf: " << config_.minSamplesLeaf << std::endl;

  DecisionTreeResult result;

  if (data.rows() == 0 || data.cols() == 0)
  {
    throw std::runtime_error("Empty data provided to decision tree");
  }

  size_t numFeatures = data.cols() - 1; // 最後の列はターゲット
  size_t numSamples = data.rows();

  if (numFeatures == 0)
  {
    throw std::runtime_error("No features in data");
  }

  // すべてのインデックスを作成
  std::vector<size_t> allIndices(numSamples);
  std::iota(allIndices.begin(), allIndices.end(), 0);

  // 決定木を構築
  root_ = buildTree(data, allIndices, 0, numFeatures);

  // 予測を実行
  result.predictions.resize(numSamples);
  size_t targetCol = data.cols() - 1;
  size_t correct = 0;

  // クラス数をカウント
  std::map<int, size_t> classCounts;
  for (size_t i = 0; i < numSamples; ++i)
  {
    int trueLabel = static_cast<int>(data.data[i][targetCol]);
    classCounts[trueLabel]++;

    // 予測
    std::vector<double> sample(data.data[i].begin(), data.data[i].end() - 1);
    result.predictions[i] = predictSample(root_.get(), sample);

    if (result.predictions[i] == trueLabel)
    {
      correct++;
    }
  }

  // 精度を計算
  result.accuracy = static_cast<double>(correct) / numSamples;
  result.numClasses = classCounts.size();

  // クラスカウントを保存
  for (const auto &pair : classCounts)
  {
    result.classCounts.push_back(pair.second);
  }

  std::cout << "  Accuracy: " << result.accuracy << std::endl;
  std::cout << "  Number of classes: " << result.numClasses << std::endl;
  std::cout << "  Correct predictions: " << correct << " / " << numSamples << std::endl;

  return result;
}
