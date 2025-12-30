cmake_minimum_required(VERSION 3.10)
project(Wasser)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

include_directories(headers)

set(SOURCES
    src/Fusion.cpp
    src/main.cpp
    src/JsonLoader.cpp
)

add_executable(fusion ${SOURCES})
