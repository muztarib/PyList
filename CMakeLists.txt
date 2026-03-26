cmake_minimum_required(VERSION 3.14)
project(PyListProject)

set(CMAKE_CXX_STANDARD 17)

add_library(PyListLib INTERFACE)
target_include_directories(PyListLib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(PyListTests test.cpp)
target_link_libraries(PyListTests PRIVATE PyListLib)

add_executable(PyListDemo main.cpp)
target_link_libraries(PyListDemo PRIVATE PyListLib)
