# examples/CMakeLists.txt
# パイプライン利用例の実行可能ファイルをビルド

cmake_minimum_required(VERSION 3.8)

# 実行可能ファイルを作成
add_executable(SolidCppPipelineExample1
    src/main.cpp
    src/CsvDataSetLoader.cpp
    src/DataNormalizer.cpp
    src/TrainLinearRegression.cpp
    src/PredictLinearRegression.cpp
    src/CsvResultWriter.cpp
)

# C++標準を設定
set_property(TARGET SolidCppPipelineExample1 PROPERTY CXX_STANDARD 20)

# インクルードディレクトリを設定
target_include_directories(SolidCppPipelineExample1
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_SOURCE_DIR}/include"
)

# PipelineFrameworkライブラリにリンク
target_link_libraries(SolidCppPipelineExample1
    PRIVATE
        SolidCppPipelineFramework
)
