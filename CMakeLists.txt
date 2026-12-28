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
add_compile_options(-c -Wall -O3 -std=c++26)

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