cmake_minimum_required(VERSION 3.23)
project(InflatelibTest)

find_package(inflatelib REQUIRED)

add_executable(inflatelibtestc inflatelibtest.c)
target_link_libraries(inflatelibtestc PRIVATE inflatelib)
