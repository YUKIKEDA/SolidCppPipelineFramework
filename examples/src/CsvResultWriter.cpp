#include <CsvResultWriter.h>
#include <iostream>
#include <fstream>
#include <iomanip>

CsvResultWriter::CsvResultWriter(CsvResultWriterConfig config) : config_(config)
{
}

void CsvResultWriter::execute(const LinearRegressionResult &result)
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
  file << "Intercept," << result.intercept << std::endl;
  file << "R_Squared," << result.rSquared << std::endl;
  file << "MSE," << result.mse << std::endl;

  // 係数を書き込み
  file << "Coefficients,";
  for (size_t i = 0; i < result.coefficients.size(); ++i)
  {
    file << result.coefficients[i];
    if (i < result.coefficients.size() - 1)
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