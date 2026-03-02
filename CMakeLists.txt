cmake_minimum_required(VERSION 3.16)
project(sol2cpn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include paths: your headers + third-party headers
include_directories(
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/third_party
)

# Compile only .cpp from src/ plus the app entry point
file(GLOB SRC_CPP "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(sol2cpn
  ${CMAKE_SOURCE_DIR}/app/main.cpp
  ${SRC_CPP}
)
