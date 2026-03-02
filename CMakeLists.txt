cmake_minimum_required(VERSION 3.16)
project(sol2cpn LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Make headers visible
include_directories(${CMAKE_SOURCE_DIR}/include)

# Collect sources from include/ and src/
file(GLOB INCLUDE_CPP "${CMAKE_SOURCE_DIR}/include/*.cpp")
file(GLOB SRC_CPP     "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_executable(sol2cpn
  ${CMAKE_SOURCE_DIR}/main.cpp
  ${INCLUDE_CPP}
  ${SRC_CPP}
)
