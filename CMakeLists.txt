# CMakeList.txt : PipelineFramework の CMake プロジェクト。ソースを含めて、次を定義します:
# プロジェクト専用ロジックはこちらです。
#
cmake_minimum_required (VERSION 3.8)

# サポートされている場合は、MSVC コンパイラのホット リロードを有効にします。
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("SolidCppPipelineFramework")

# ソースファイルを検索
file(GLOB_RECURSE SOURCES 
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" 
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx"
)

# ソースファイルがある場合はSTATICライブラリ、ない場合はINTERFACEライブラリを作成
if(SOURCES)
  add_library(SolidCppPipelineFramework STATIC ${SOURCES})
else()
  add_library(SolidCppPipelineFramework INTERFACE)
endif()

# C++標準を設定
if (CMAKE_VERSION VERSION_GREATER 3.12)
  if(SOURCES)
    set_property(TARGET SolidCppPipelineFramework PROPERTY CXX_STANDARD 20)
  else()
    set_property(TARGET SolidCppPipelineFramework PROPERTY INTERFACE_CXX_STANDARD 20)
  endif()
endif()

# ヘッダーファイルを追加（インターフェースとして公開）
if(SOURCES)
  # STATICライブラリの場合
  target_include_directories(SolidCppPipelineFramework 
    PUBLIC 
      "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/src"
  )
else()
  # INTERFACEライブラリの場合
  target_include_directories(SolidCppPipelineFramework 
    INTERFACE 
      "${CMAKE_CURRENT_SOURCE_DIR}/include"
  )
endif()

# 利用例を追加
add_subdirectory(examples/example1)
add_subdirectory(examples/example2)

# TODO: テストを追加し、必要な場合は、ターゲットをインストールします。
