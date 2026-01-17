#include <CsvDataSetLoader.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

DataSet CsvDataSetLoader::execute(const std::string &filePath)
{
  std::cout << "Loading data from " << filePath << std::endl;

  DataSet dataSet;
  std::ifstream file(filePath);

  if (!file.is_open())
  {
    throw std::runtime_error("Failed to open file: " + filePath);
  }

  std::string line;
  bool isFirstLine = true;

  while (std::getline(file, line))
  {
    // 空行をスキップ
    if (line.empty() || std::all_of(line.begin(), line.end(), ::isspace))
    {
      continue;
    }

    std::istringstream iss(line);
    std::string cell;
    std::vector<double> row;

    // 最初の行はヘッダーとして扱う（オプション）
    if (isFirstLine)
    {
      while (std::getline(iss, cell, ','))
      {
        // 前後の空白を削除
        cell.erase(0, cell.find_first_not_of(" \t"));
        cell.erase(cell.find_last_not_of(" \t") + 1);
        dataSet.featureNames.push_back(cell);
      }
      isFirstLine = false;
      continue;
    }

    // データ行を解析
    while (std::getline(iss, cell, ','))
    {
      try
      {
        double value = std::stod(cell);
        row.push_back(value);
      }
      catch (const std::exception &)
      {
        // 数値変換に失敗した場合は0.0を使用
        row.push_back(0.0);
      }
    }

    if (row.size() < 2)
    {
      continue; // 少なくとも特徴量とターゲットが必要
    }

    // 最後の列をターゲット、それ以外を特徴量とする
    std::vector<double> features(row.begin(), row.end() - 1);
    double target = row.back();

    dataSet.features.push_back(features);
    dataSet.targets.push_back(target);
  }

  file.close();

  std::cout << "Loaded " << dataSet.size() << " samples with " << dataSet.numFeatures() << " features" << std::endl;

  return dataSet;
}
