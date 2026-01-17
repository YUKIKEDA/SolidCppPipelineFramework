#include <iostream>
#include <PipelineFactory.h>
#include <IPipelineStep.h>
#include <CsvDataSetLoader.h>
#include <DataNormalizer.h>
#include <LinearRegression.h>
#include <CsvResultWriter.h>
#include <LinearRegressionConfig.h>
#include <DataSet.h>
#include <Array2D.h>
#include <LinearRegressionResult.h>
#include <memory>

int main()
{
  std::cout << "=== PipelineFramework 利用例 ===" << std::endl;
  std::cout << std::endl;

  try
  {
    // ステップ1: CSVデータセットローダーを作成
    auto csvDataSetLoader = std::make_shared<CsvDataSetLoader>();

    // ステップ2: データ正規化ステップを作成
    auto dataNormalizer = std::make_shared<DataNormalizer>();

    // ステップ3: 線形回帰ステップを作成（設定付き）
    LinearRegressionConfig config;
    auto linearRegression = std::make_shared<LinearRegression>(config);

    // ステップ4: CSV結果ライターを作成
    auto csvResultWriter = std::make_shared<CsvResultWriter>();

    // パイプラインを構築: 各ステップをチェーンで接続
    std::cout << "パイプラインを構築中..." << std::endl;
    auto pipeline = PipelineFactory::start<std::string, DataSet>(std::static_pointer_cast<IPipelineStep<std::string, DataSet>>(csvDataSetLoader))
                        .addStep(std::static_pointer_cast<IPipelineStep<DataSet, Array2D>>(dataNormalizer))
                        .addStep(std::static_pointer_cast<IPipelineStep<Array2D, LinearRegressionResult>>(linearRegression))
                        .addStep(std::static_pointer_cast<IPipelineStep<LinearRegressionResult, void>>(csvResultWriter))
                        .build();

    // パイプラインを実行
    std::cout << std::endl;
    std::cout << "パイプラインを実行中..." << std::endl;
    std::string inputFilePath = "data.csv";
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
