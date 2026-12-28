add_library(OMSModule
    STATIC
        src/order_management_system.cpp
        src/position/position.cpp
        src/position/position_manager.cpp
        src/risk/risk_manager.cpp
        include/order_gateway.hpp
        include/gateway_event.hpp
)

target_include_directories(OMSModule
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(OMSModule
    PUBLIC
        cxx_std_26
)

target_link_libraries(OMSModule
    PUBLIC
        TradingCore
        TradingCommon
        TradingMessages
        TradingMetrics
        TradingLogging
        TradingConfiguration
    PRIVATE
        TradingPlatformCompilerOptions
)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------

message("TRADING_PLATFORM_BUILD_TESTS = ${TRADING_PLATFORM_BUILD_TESTS}")
if(TRADING_PLATFORM_BUILD_TESTS)
    add_executable(OMSModuleTests
        tests/test_main.cpp
        tests/test_execution_reports.cpp
        tests/test_order_creation.cpp
        tests/test_order_lifecycle.cpp
        tests/test_order_modification.cpp
        tests/test_order_submission.cpp
        tests/test_order_validation.cpp
        tests/test_risk_management.cpp

        # tests/test_oms_events.cpp
        # tests/test_mass_operations.cpp
        # tests/test_position_management.cpp
        # tests/test_robustness_edge_cases.cpp
        # tests/test_strategy_events.cpp
    )

    target_include_directories(OMSModuleTests
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/tests
    )

    target_compile_features(OMSModuleTests
        PRIVATE
            cxx_std_26
    )

    target_link_libraries(OMSModuleTests
        PRIVATE
            pthread
            OMSModule
            TradingTesting
            TradingPlatformCompilerOptions
    )

    add_test(
        NAME OMSModuleTests
        COMMAND OMSModuleTests
    )
endif()