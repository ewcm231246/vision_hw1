cmake_minimum_required(VERSION 3.16)
project(vision_hw1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 如果 find_package 找不到 OpenCV，手动指定：
#   cmake -S . -B build -DOpenCV_DIR="C:/opencv/build/x64/vc16/lib"
find_package(OpenCV REQUIRED)
message(STATUS "Found OpenCV ${OpenCV_VERSION}")

add_executable(vision_hw1 src/main.cpp)

target_include_directories(vision_hw1 PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(vision_hw1 PRIVATE ${OpenCV_LIBS})

# 源码里有中文注释：告诉 MSVC 按 UTF-8 读，避免 C4819 警告/乱码
if(MSVC)
    target_compile_options(vision_hw1 PRIVATE /utf-8)
endif()

# 让 VS 里 F5 调试时的"工作目录"是工程根目录，
# 这样代码里的相对路径 "images/2.png" 才能找到文件。
set_target_properties(vision_hw1 PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
