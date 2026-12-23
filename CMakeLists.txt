cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

set(CMAKE_CXX_STANDARD 26)

project(TradingPlatform
    VERSION 1.0.0
    DESCRIPTION "Modular Low Latency Trading Platform"
    LANGUAGES CXX
)

# 5.15 - My home Ubuntu-20.04
if (CMAKE_SYSTEM_VERSION MATCHES "5.15")
    set(THIRD_PARTY_DIR /home/andtokm/DiskS/ProjectsUbuntu/third_party)
    set(EXTRA_LIBS tbb)
else()
    set(THIRD_PARTY_DIR /home/andtokm/Projects/third_party)
endif()

include(cmake/ProjectSettings.cmake)
include(cmake/CompilerOptions.cmake)
include(cmake/Dependencies.cmake)

set(CMAKE_CXX_STANDARD 26)
add_compile_options(-c -Wall -O3 -std=c++26)

add_subdirectory(libraries/Core)
add_subdirectory(libraries/Common)
add_subdirectory(libraries/Logging)
add_subdirectory(libraries/Metrics)
add_subdirectory(libraries/Configuration)
add_subdirectory(libraries/Network)

# add_subdirectory(libraries/Contracts)

# ---------------------------------------------------------------------------
# Modules
# ---------------------------------------------------------------------------

# add_subdirectory(modules/OMS)

# ---------------------------------------------------------------------------
# Applications
# ---------------------------------------------------------------------------

# add_subdirectory(applications/TradingPlatform)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------

if (TRADING_PLATFORM_BUILD_TESTS)
    enable_testing()
    # add_subdirectory(tests)
endif()

# ---------------------------------------------------------------------------
# Benchmarks
# ---------------------------------------------------------------------------

if (TRADING_PLATFORM_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

# include_directories(${SOURCES})
# include_directories(${TESTS})

add_executable(${PROJECT_NAME}
        main.cpp

#[[
        ${CORE}/price.hpp
        ${CORE}/quantity.hpp
        ${CORE}/instrument.hpp
        ${CORE}/timestamp.hpp
        ${CORE}/types.hpp
        ${CORE}/types.cpp

        ${CONFIG}/config.hpp
        ${CONFIG}/json_config_loader.hpp
        ${CONFIG}/json_config_loader.cpp
        ${CONFIG}/config_utils.cpp
        ${CONFIG}/config_utils.hpp

        ${EXCHANGES}/exchange_type.hpp
        ${EXCHANGES}/exchange_factory.hpp
        ${EXCHANGES}/exchange_factory_registry.hpp
        ${EXCHANGES}/exchange_factory_registry.cpp

        ${EXCHANGES}/mock_exchange/mock_exchange_factory.hpp
        ${EXCHANGES}/mock_exchange/mock_exchange_factory.cpp
        ${EXCHANGES}/mock_exchange/mock_order_gateway.cpp
        ${EXCHANGES}/mock_exchange/mock_order_gateway.cpp

        ${LOGGING}/logger.hpp
        ${LOGGING}/spdlog_logger.hpp
        ${LOGGING}/spdlog_logger.cpp
        ${LOGGING}/logger_factory.hpp
        ${LOGGING}/logger_factory.cpp

        ${NETWORK}/network_runtime.cpp
        ${NETWORK}/network_runtime.hpp

        ${RISK}/risk.hpp
        ${RISK}/risk_limits.hpp
        ${RISK}/risk_manager.hpp
        ${RISK}/risk_manager.cpp

        ${POSITION}/position.hpp
        ${POSITION}/position.cpp
        ${POSITION}/position_manager.hpp
        ${POSITION}/position_manager.cpp

        ${METRICS}/counter.hpp
        ${METRICS}/metrics.hpp
        ${METRICS}/metric_type.hpp
        ${METRICS}/metrics_collector.hpp
        ${METRICS}/metrics_collector.cpp

        ${ORDER_MANAGEMENT}/interfaces/order_gateway.hpp
        ${ORDER_MANAGEMENT}/model/order.hpp
        ${ORDER_MANAGEMENT}/order_management_system.cpp

        ${TESTS}/oms/test_order_validation.cpp
        ${TESTS}/oms/test_order_creation.cpp
        ${TESTS}/oms/test_risk_management.cpp
        ${TESTS}/oms/test_order_submission.cpp
        ${TESTS}/oms/test_execution_reports.cpp
        ${TESTS}/oms/test_order_lifecycle.cpp

        ${TESTS}/oms/test_order_modification.cpp

        # test_oms_events.cpp
        # test_mass_operations.cpp
        # test_position_management.cpp
        # test_robustness_edge_cases.cpp
        # test_strategy_events.cpp
#]]
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        pthread
        TradingCore
        TradingCommon
)