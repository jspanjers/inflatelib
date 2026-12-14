cmake_minimum_required(VERSION 3.23)
project(InflatelibTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(inflatelib REQUIRED)

add_executable(inflatelibtestcpp inflatelibtest.cpp)
target_link_libraries(inflatelibtestcpp PRIVATE inflatelib)
