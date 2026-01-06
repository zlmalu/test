cmake_minimum_required(VERSION 3.20)

# 这个运行环境里 /usr/bin/c++ 可能指向 clang++，但缺少 libstdc++.so
# 会导致 CMake 的编译器自检链接失败。这里优先选择 g++，保证开箱即用。
if(NOT DEFINED CMAKE_CXX_COMPILER)
  if(EXISTS "/usr/bin/g++")
    set(CMAKE_CXX_COMPILER "/usr/bin/g++" CACHE FILEPATH "C++ compiler" FORCE)
  endif()
endif()

project(aps_scheduler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(aps
  src/main.cpp
  src/aps_scheduler.cpp
  src/text_parser.cpp
)

target_include_directories(aps PRIVATE src)

