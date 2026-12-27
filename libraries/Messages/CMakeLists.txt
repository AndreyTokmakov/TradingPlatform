add_library(TradingMessages INTERFACE)

target_include_directories(TradingMessages
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingMessages
    INTERFACE
        cxx_std_26
)

target_link_libraries(TradingMessages
    INTERFACE
        TradingCore
)