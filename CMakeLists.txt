# Void Buzz — the native libraries (the Hive simulation itself is planned in
# Python; see okf/index.md, assumption 1). Today: locate.
cmake_minimum_required(VERSION 3.20)
project(voidbuzz CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(VOIDBUZZ_TESTS ON)
enable_testing()
add_subdirectory(locate)
