#include <iostream>
#include <PipelineFactory.h>
#include <IPipelineStep.h>
#include <CsvDataSetLoader.h>
#include <DataNormalizer.h>
#include <TrainDecisionTree.h>
#include <PredictDecisionTree.h>
#include <DecisionTreeResultWriter.h>
#include <CsvResultWriterConfig.h>
#include <DecisionTreeConfig.h>
#include <DecisionTreeModel.h>
#include <DataSet.h>
#include <Array2D.h>
#include <DecisionTreeResult.h>
#include <memory>
#include <string>

void printUsage(const char *programName)
{
  std::cout << "使用方法: " << programName << " [訓練データCSV] [予測データCSV] [出力CSV]" << std::endl;
  std::cout << "  訓練データCSV: 学習に使用するCSVファイルのパス（デフォルト: train_data.csv）" << std::endl;
  std::cout << "  予測データCSV: 予測に使用するCSVファイルのパス（デフォルト: pred_data.csv）" << std::endl;
  std::cout << "  出力CSV: 結果を書き込むCSVファイルのパス（デフォルト: decision_tree_result.csv）" << std::endl;
}

int main(int argc, char *argv[])
{
  std::cout << "=== PipelineFramework 利用例2: 決定木分類（学習→予測） ===" << std::endl;
  std::cout << std::endl;

  // コマンドライン引数からファイルパスを取得
  std::string trainDataPath = "train_data.csv";
  std::string predDataPath = "pred_data.csv";
  std::string outputFilePath = "decision_tree_result.csv";

  if (argc > 1)
  {
    trainDataPath = argv[1];
  }

  if (argc > 2)
  {
    predDataPath = argv[2];
  }

  if (argc > 3)
  {
    outputFilePath = argv[3];
  }

  if (argc > 4)
  {
    std::cerr << "エラー: 引数が多すぎます。" << std::endl;
    printUsage(argv[0]);
    return 1;
  }

  std::cout << "訓練データファイル: " << trainDataPath << std::endl;
  std::cout << "予測データファイル: " << predDataPath << std::endl;
  std::cout << "出力ファイル: " << outputFilePath << std::endl;
  std::cout << std::endl;

  try
  {
    // ========== 学習パイプライン ==========
    std::cout << "【学習フェーズ】" << std::endl;
    std::cout << "================" << std::endl;

    // ステップ1: CSVデータセットローダーを作成
    auto trainCsvLoader = std::make_shared<CsvDataSetLoader>();

    // ステップ2: データ正規化ステップを作成
    auto trainDataNormalizer = std::make_shared<DataNormalizer>();

    // ステップ3: 決定木学習ステップを作成
    DecisionTreeConfig config;
    config.maxDepth = 5;
    config.minSamplesSplit = 2;
    config.minSamplesLeaf = 1;
    auto trainDecisionTree = std::make_shared<TrainDecisionTree>(config);

    // 学習パイプラインを構築
    std::cout << "学習パイプラインを構築中..." << std::endl;
    auto trainPipeline = PipelineFactory::start<std::string, DataSet>(trainCsvLoader)
                             .addStep<DataSet, Array2D>(trainDataNormalizer)
                             .addStep<Array2D, DecisionTreeModel>(trainDecisionTree)
                             .build();

    // 学習パイプラインを実行
    std::cout << std::endl;
    DecisionTreeModel model = trainPipeline->run(trainDataPath);
    std::cout << "学習が完了しました。" << std::endl;
    std::cout << std::endl;

    // ========== 予測パイプライン ==========
    std::cout << "【予測フェーズ】" << std::endl;
    std::cout << "================" << std::endl;

    // ステップ1: CSVデータセットローダーを作成
    auto predCsvLoader = std::make_shared<CsvDataSetLoader>();

    // ステップ2: データ正規化ステップを作成（学習時と同じ正規化を使用）
    auto predDataNormalizer = std::make_shared<DataNormalizer>();

    // ステップ3: 決定木予測ステップを作成（学習済みモデルを使用）
    auto predictDecisionTree = std::make_shared<PredictDecisionTree>(std::move(model));

    // ステップ4: CSV結果ライターを作成
    CsvResultWriterConfig writerConfig(outputFilePath);
    auto decisionTreeResultWriter = std::make_shared<DecisionTreeResultWriter>(writerConfig);

    // 予測パイプラインを構築
    std::cout << "予測パイプラインを構築中..." << std::endl;
    auto predPipeline = PipelineFactory::start<std::string, DataSet>(predCsvLoader)
                            .addStep<DataSet, Array2D>(predDataNormalizer)
                            .addStep<Array2D, DecisionTreeResult>(predictDecisionTree)
                            .addStep<DecisionTreeResult, void>(decisionTreeResultWriter)
                            .build();

    // 予測パイプラインを実行
    std::cout << std::endl;
    predPipeline->run(predDataPath);

    std::cout << std::endl;
    std::cout << "パイプラインの実行が完了しました。" << std::endl;
  }
  catch (const std::exception &e)
  {
    std::cerr << "エラー: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
