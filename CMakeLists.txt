cmake_minimum_required(VERSION 3.16)
project(mini_ecu_runtime C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# ---------------------------------------------------------------------------
# Build options
# ---------------------------------------------------------------------------
option(ENABLE_COVERAGE "Build with gcov coverage instrumentation" OFF)

if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ---------------------------------------------------------------------------
# Core runtime library (C)
# ---------------------------------------------------------------------------
add_library(ecu_runtime STATIC
    src/scheduler.c
    src/signal_layer.c
)

target_include_directories(ecu_runtime PUBLIC include)

# ---------------------------------------------------------------------------
# Simulation executable (main harness)
# ---------------------------------------------------------------------------
add_executable(ecu_sim src/main.c)
target_link_libraries(ecu_sim PRIVATE ecu_runtime)

# ---------------------------------------------------------------------------
# Tests (C++ / Google Test) — added in Month 3
# ---------------------------------------------------------------------------
enable_testing()

find_package(GTest QUIET)

if(GTest_FOUND)
    add_subdirectory(tests)
else()
    message(STATUS "Google Test not found — skipping tests. "
                   "Install with: sudo apt install libgtest-dev  (Ubuntu) "
                   "or brew install googletest  (macOS)")
endif()
