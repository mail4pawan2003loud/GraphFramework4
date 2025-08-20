cmake_minimum_required(VERSION 3.10)
project(graph_CV_multiframe)
set(CMAKE_CXX_STANDARD 17)

include_directories(framework/include)

add_executable(test_graph test/test_graph.cpp)
add_executable(test_multiframe test/test_multiframe.cpp)
