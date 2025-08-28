cmake_minimum_required(VERSION 3.15)
project(timber-cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(timber INTERFACE)
target_include_directories(timber INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

install(DIRECTORY include/ DESTINATION include)