cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

set(CMAKE_CXX_STANDARD 26)

project(TradingPlatform
    VERSION 1.0.0
    DESCRIPTION "Modular Low Latency Trading Platform"
    LANGUAGES CXX
)

# 5.15 - My home Ubuntu-20.04
if (CMAKE_SYSTEM_VERSION MATCHES "5.15")
    set(THIRD_PARTY_DIR /home/andtokm/DiskS/ProjectsUbuntu/third_party)
    set(EXTRA_LIBS tbb)
else()
    set(THIRD_PARTY_DIR /home/andtokm/Projects/third_party)
endif()

include(cmake/ProjectSettings.cmake)
include(cmake/CompilerOptions.cmake)
include(cmake/Dependencies.cmake)

set(CMAKE_CXX_STANDARD 26)
add_compile_options(-c
    -Wall
    -Wextra
    -Wpedantic

    # C++ correctness
    -Wshadow
    -Wstrict-aliasing
    -Wold-style-cast
    -Wzero-as-null-pointer-constant
    -Woverloaded-virtual
    -Wnon-virtual-dtor
    -Wdelete-non-virtual-dtor
    -Wctor-dtor-privacy
    -Wuseless-cast
    -Wextra-semi

    # Logical errors
    -Wduplicated-cond
    -Wduplicated-branches
    -Wlogical-op
    -Wswitch-enum
    -Wempty-body

    # Type conversions
    -Wconversion
    -Wsign-conversion
    -Wdouble-promotion

    # Memory and alignment
    -Wcast-qual
    -Wcast-align
    -Wnull-dereference
    -Walloca
    -Wvla
    -Wpacked
    -Wpacked-not-aligned
    -Wmismatched-new-delete
    -Walloc-zero

    # Control flow
    -Wimplicit-fallthrough
    -Wterminate
    -Werror=return-type

    -O3
    -std=c++26
)

add_subdirectory(libraries/Core)
add_subdirectory(libraries/Common)
add_subdirectory(libraries/Logging)
add_subdirectory(libraries/Metrics)
add_subdirectory(libraries/Configuration)
add_subdirectory(libraries/Network)
add_subdirectory(libraries/Messages)
add_subdirectory(libraries/Testing)

# ---------------------------------------------------------------------------
# Modules
# ---------------------------------------------------------------------------

add_subdirectory(modules/OMS)
add_subdirectory(modules/Strategy)
add_subdirectory(modules/BookBuilder)

# ---------------------------------------------------------------------------
# Applications
# ---------------------------------------------------------------------------

# add_subdirectory(applications/TradingPlatform)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------

if (TRADING_PLATFORM_BUILD_TESTS)
    enable_testing()
    # add_subdirectory(tests)
endif()

# ---------------------------------------------------------------------------
# Benchmarks
# ---------------------------------------------------------------------------

if (TRADING_PLATFORM_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

# include_directories(${SOURCES})
# include_directories(${TESTS})

add_executable(${PROJECT_NAME}
    main.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        pthread
        TradingConfiguration
        TradingCore
        TradingCommon
        TradingMessages
        TradingMetrics
        TradingLogging
)