#include <iostream>
#include <PipelineFactory.h>
#include <IPipelineStep.h>
#include <CsvDataSetLoader.h>
#include <DataNormalizer.h>
#include <LinearRegression.h>
#include <CsvResultWriter.h>
#include <CsvResultWriterConfig.h>
#include <LinearRegressionConfig.h>
#include <DataSet.h>
#include <Array2D.h>
#include <LinearRegressionResult.h>
#include <memory>
#include <string>

void printUsage(const char *programName)
{
  std::cout << "使用方法: " << programName << " [入力CSVファイルパス] [出力CSVファイルパス]" << std::endl;
  std::cout << "  入力CSVファイルパス: 読み込むCSVファイルのパス（デフォルト: data.csv）" << std::endl;
  std::cout << "  出力CSVファイルパス: 結果を書き込むCSVファイルのパス（デフォルト: regression_result.csv）" << std::endl;
}

int main(int argc, char *argv[])
{
  std::cout << "=== PipelineFramework 利用例 ===" << std::endl;
  std::cout << std::endl;

  // コマンドライン引数からファイルパスを取得
  std::string inputFilePath = "data.csv";
  std::string outputFilePath = "regression_result.csv";

  if (argc > 1)
  {
    inputFilePath = argv[1];
  }

  if (argc > 2)
  {
    outputFilePath = argv[2];
  }

  if (argc > 3)
  {
    std::cerr << "エラー: 引数が多すぎます。" << std::endl;
    printUsage(argv[0]);
    return 1;
  }

  std::cout << "入力ファイル: " << inputFilePath << std::endl;
  std::cout << "出力ファイル: " << outputFilePath << std::endl;
  std::cout << std::endl;

  try
  {
    // ステップ1: CSVデータセットローダーを作成
    auto csvDataSetLoader = std::make_shared<CsvDataSetLoader>();

    // ステップ2: データ正規化ステップを作成
    auto dataNormalizer = std::make_shared<DataNormalizer>();

    // ステップ3: 線形回帰ステップを作成
    LinearRegressionConfig config;
    auto linearRegression = std::make_shared<LinearRegression>(config);

    // ステップ4: CSV結果ライターを作成
    CsvResultWriterConfig writerConfig(outputFilePath);
    auto csvResultWriter = std::make_shared<CsvResultWriter>(writerConfig);

    // パイプラインを構築: 各ステップをチェーンで接続
    std::cout << "パイプラインを構築中..." << std::endl;
    auto pipeline = PipelineFactory::start<std::string, DataSet>(csvDataSetLoader)
                        .addStep<DataSet, Array2D>(dataNormalizer)
                        .addStep<Array2D, LinearRegressionResult>(linearRegression)
                        .addStep<LinearRegressionResult, void>(csvResultWriter)
                        .build();

    // パイプラインを実行
    std::cout << std::endl;
    std::cout << "パイプラインを実行中..." << std::endl;
    pipeline->run(inputFilePath);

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
