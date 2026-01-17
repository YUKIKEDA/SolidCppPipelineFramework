# examples/example2/CMakeLists.txt
# パイプライン利用例2（決定木分類）の実行可能ファイルをビルド

cmake_minimum_required(VERSION 3.8)

# 実行可能ファイルを作成
add_executable(SolidCppPipelineExample2
  src/main.cpp
  src/CsvDataSetLoader.cpp
  src/DataNormalizer.cpp
  src/TrainDecisionTree.cpp
  src/PredictDecisionTree.cpp
  src/DecisionTreeResultWriter.cpp
)

# C++標準を設定
set_property(TARGET SolidCppPipelineExample2 PROPERTY CXX_STANDARD 20)

# インクルードディレクトリを設定
target_include_directories(SolidCppPipelineExample2
  PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/include"
)

# PipelineFrameworkライブラリにリンク
target_link_libraries(SolidCppPipelineExample2
  PRIVATE
    SolidCppPipelineFramework
)
