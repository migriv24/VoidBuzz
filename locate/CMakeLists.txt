# voidbuzz_locate — relative positions from noisy signals (voidbuzz/locate.hpp).
# Pure C++20, no dependencies, so any host can add_subdirectory() it:
#   add_subdirectory("${VOIDBUZZ_ROOT}/locate" voidbuzz_locate)
#   target_link_libraries(app PRIVATE voidbuzz_locate)
cmake_minimum_required(VERSION 3.20)
project(voidbuzz_locate CXX)

if(NOT TARGET voidbuzz_locate)
  add_library(voidbuzz_locate STATIC src/locate.cpp)
  target_include_directories(voidbuzz_locate PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
  target_compile_features(voidbuzz_locate PUBLIC cxx_std_20)
  set_target_properties(voidbuzz_locate PROPERTIES POSITION_INDEPENDENT_CODE ON)
endif()

# The tests only when this is the project being built, not inside a host.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR OR VOIDBUZZ_TESTS)
  enable_testing()
  add_executable(voidbuzz_locate_test tests/locate_test.cpp)
  target_link_libraries(voidbuzz_locate_test PRIVATE voidbuzz_locate)
  add_test(NAME locate COMMAND voidbuzz_locate_test)
endif()
