cmake_minimum_required(VERSION 3.25)

project(enigma LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Tooling (cpplint)
# ---------------------------------------------------------------------------

include(FetchContent)
set(FETCHCONTENT_BASE_DIR ${CMAKE_SOURCE_DIR}/external)

FetchContent_Declare(cpplint
  GIT_REPOSITORY https://github.com/cpplint/cpplint.git
  GIT_TAG 2.0.2
)
FetchContent_MakeAvailable(cpplint)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------

add_executable(enigma
  src/Main.cpp
)

target_compile_features(enigma PRIVATE cxx_std_23)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(enigma PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

find_package(Python3 REQUIRED COMPONENTS Interpreter)

add_test(
  NAME coding_norms
  COMMAND "${Python3_EXECUTABLE}"
          "${CMAKE_SOURCE_DIR}/external/cpplint-src/cpplint.py"
          --quiet --recursive
          "${CMAKE_SOURCE_DIR}/src"
          "${CMAKE_SOURCE_DIR}/test"
)
