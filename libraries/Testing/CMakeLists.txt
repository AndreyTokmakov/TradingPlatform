add_library(TradingTesting INTERFACE)

target_include_directories(TradingTesting
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingTesting
    INTERFACE
        cxx_std_26
)