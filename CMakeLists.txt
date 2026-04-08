cmake_minimum_required(VERSION 3.10)
project(SnakeGame_ProMax)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# 递归搜索所有核心代码目录
file(GLOB_RECURSE SOURCES 
    "main.cpp"
    "core/*.cpp"
    "systems/*.cpp"
    "gameplay/*.cpp"
    "persistence/*.cpp"
)

add_executable(SnakeGame_ProMax ${SOURCES})