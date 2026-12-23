include_guard(GLOBAL)

add_library(TradingPlatformCompilerOptions INTERFACE)

target_compile_options(TradingPlatformCompilerOptions
    INTERFACE
        $<$<CXX_COMPILER_ID:GNU,Clang>:
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
        >
)

# ---------------------------------------------------------------------------
# Sanitizers
# ---------------------------------------------------------------------------

if(TRADING_PLATFORM_ENABLE_SANITIZERS)

    target_compile_options(TradingPlatformCompilerOptions
        INTERFACE
            $<$<CXX_COMPILER_ID:GNU,Clang>:
                -fsanitize=address,undefined
                -fno-omit-frame-pointer
            >
    )

    target_link_options(TradingPlatformCompilerOptions
        INTERFACE
            $<$<CXX_COMPILER_ID:GNU,Clang>:
                -fsanitize=address,undefined
            >
    )

endif()

# ---------------------------------------------------------------------------
# Link Time Optimization
# ---------------------------------------------------------------------------

if(TRADING_PLATFORM_ENABLE_LTO)

    include(CheckIPOSupported)

    check_ipo_supported(
        RESULT IPO_SUPPORTED
        OUTPUT IPO_ERROR
    )

    if(IPO_SUPPORTED)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
    else()
        message(WARNING "LTO is not supported: ${IPO_ERROR}")
    endif()

endif()
