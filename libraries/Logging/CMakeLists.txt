add_library(TradingLogging STATIC
    logger_factory.cpp
    spdlog_logger.cpp
)

target_include_directories(TradingLogging
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingLogging
    PUBLIC
        cxx_std_26
)

target_link_libraries(TradingLogging
    PUBLIC
        TradingSpdlog
    PRIVATE
        TradingPlatformCompilerOptions
)