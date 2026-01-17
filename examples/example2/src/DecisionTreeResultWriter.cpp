#include <DecisionTreeResultWriter.h>
#include <iostream>
#include <fstream>
#include <iomanip>

DecisionTreeResultWriter::DecisionTreeResultWriter(CsvResultWriterConfig config) : config_(config)
{
}

void DecisionTreeResultWriter::execute(const DecisionTreeResult &result)
{
  std::cout << "Writing result to CSV: " << config_.outputFile << std::endl;

  std::ofstream file(config_.outputFile);
  if (!file.is_open())
  {
    std::cerr << "Warning: Failed to open output file: " << config_.outputFile << std::endl;
    return;
  }

  // 精度を設定
  file << std::fixed << std::setprecision(6);

  // ヘッダーを書き込み
  file << "Metric,Value" << std::endl;

  // 基本統計を書き込み
  file << "Accuracy," << result.accuracy << std::endl;
  file << "Number_of_Classes," << result.numClasses << std::endl;

  // クラスカウントを書き込み
  file << "Class_Counts,";
  for (size_t i = 0; i < result.classCounts.size(); ++i)
  {
    file << result.classCounts[i];
    if (i < result.classCounts.size() - 1)
    {
      file << ";";
    }
  }
  file << std::endl;

  // 予測値を書き込み
  file << "Predictions,";
  for (size_t i = 0; i < result.predictions.size(); ++i)
  {
    file << result.predictions[i];
    if (i < result.predictions.size() - 1)
    {
      file << ";";
    }
  }
  file << std::endl;

  file.close();

  std::cout << "Results written to " << config_.outputFile << std::endl;
}
