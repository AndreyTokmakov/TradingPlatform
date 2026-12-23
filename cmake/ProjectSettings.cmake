include_guard(GLOBAL)

# ---------------------------------------------------------------------------
# C++ Standard
# ---------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Build Options
# ---------------------------------------------------------------------------

option(TRADING_PLATFORM_BUILD_TESTS
      "Build unit and integration tests"
      OFF
)

option(TRADING_PLATFORM_BUILD_BENCHMARKS
      "Build performance benchmarks"
      OFF
)

option(TRADING_PLATFORM_ENABLE_SANITIZERS
      "Enable address and undefined behavior sanitizers"
      OFF
)

option(TRADING_PLATFORM_ENABLE_LTO
      "Enable Link Time Optimization"
      OFF
)

# ---------------------------------------------------------------------------
# Build Type
# ---------------------------------------------------------------------------

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)

    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        Debug
        Release
        RelWithDebInfo
        MinSizeRel
    )
endif()

# ---------------------------------------------------------------------------
# Output Directories
# ---------------------------------------------------------------------------

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY
    ${CMAKE_BINARY_DIR}/lib
)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
    ${CMAKE_BINARY_DIR}/lib
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    ${CMAKE_BINARY_DIR}/bin
)
