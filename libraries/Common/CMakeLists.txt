add_library(TradingCommon INTERFACE)

target_include_directories(TradingCommon
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingCommon
    INTERFACE
        cxx_std_26
)

target_link_libraries(TradingCommon
    INTERFACE
        TradingCore
        TradingPlatformCompilerOptions
)