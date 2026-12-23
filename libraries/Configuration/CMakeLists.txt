add_library(TradingConfiguration STATIC
    config_utils.cpp
    json_config_loader.cpp
)

target_include_directories(TradingConfiguration
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingConfiguration
    PUBLIC
        cxx_std_26
)

target_link_libraries(TradingConfiguration
    PUBLIC
        TradingCore
        TradingJson
    PRIVATE
        TradingPlatformCompilerOptions
)