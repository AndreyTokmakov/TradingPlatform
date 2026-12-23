add_library(TradingMetrics STATIC
    metrics_collector.cpp
)

target_include_directories(TradingMetrics
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingMetrics
    PUBLIC
        cxx_std_26
)

target_link_libraries(TradingMetrics
    PUBLIC
        TradingCore
    PRIVATE
        TradingPlatformCompilerOptions
)