add_library(BookBuilderModule
    STATIC
        src/book_builder_module.cpp
        include/book_builder_module.hpp
        include/order_book.hpp
        src/order_book.cpp
        src/book_builder.cpp
        src/book_builder.hpp

        src/market_event_dispatcher.hpp
        src/market_event_dispatcher.cpp
)

target_include_directories(BookBuilderModule
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(BookBuilderModule
    PUBLIC
        cxx_std_26
)

target_link_libraries(BookBuilderModule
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

#[[
# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------

if(TRADING_PLATFORM_BUILD_TESTS)
    add_executable(BookBuilderModuleTests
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

    target_include_directories(BookBuilderModuleTests
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/tests
    )

    target_compile_features(BookBuilderModuleTests
        PRIVATE
            cxx_std_26
    )

    target_link_libraries(BookBuilderModuleTests
        PRIVATE
            pthread
            BookBuilderModule
            TradingTesting
            TradingPlatformCompilerOptions
    )

    add_test(
        NAME BookBuilderModuleTests
        COMMAND BookBuilderModuleTests
    )
endif()
#]]