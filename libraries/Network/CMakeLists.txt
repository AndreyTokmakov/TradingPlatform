add_library(TradingNetwork STATIC
    network_runtime.cpp
    rest_client.cpp
    web_socket_client.cpp
)

target_include_directories(TradingNetwork
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(TradingNetwork
    PUBLIC
        cxx_std_26
)

target_link_libraries(TradingNetwork
    PUBLIC
        TradingBoost
    PRIVATE
        TradingPlatformCompilerOptions
)