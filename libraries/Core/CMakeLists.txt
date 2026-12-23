add_library(TradingCore STATIC
    types.cpp
)

target_include_directories(TradingCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingCore
    PUBLIC
        cxx_std_26
)

target_link_libraries(TradingCore
    PUBLIC
        TradingPlatformCompilerOptions
)