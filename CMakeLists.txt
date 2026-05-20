cmake_minimum_required(VERSION 3.16)
project(LR3_SequenceProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(LR3_SequenceProject
    src/main.cpp
    src/Tests.cpp
)
