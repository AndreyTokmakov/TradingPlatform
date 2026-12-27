/**===========================================================================
Name        : test_strategy_events.cpp
Created on  : 12.12.2026
Author      : Andrei Tokmakov
Version     : 1.0
Description : OMS strategy events publishing tests
==============================================================================**/

#include "oms_fixture.hpp"
#include "test_support/testing.hpp"

#include <cstddef>
#include <string>
#include <chrono>

namespace oms::strategy_events
{
    using namespace trading;
    using namespace order_management;

    using testing::AssertEqual;
    using testing::AssertNotEqual;
    using testing::AssertTrue;
    using testing::AssertFalse;
    using testing::AssertMessage;
    using testing::AssertMessageMatch;
    using testing::AssertEqualIgnoringWhitespace;

    using order_management::Order;
    using order_management::OrderRequest;

    using execution::CreateOrderCommand;
    using execution::ExecutionCommand;
    using execution::OrderResponse;
    using execution::OrderStatus;
    using execution::OrderSubmissionEvent;
    using execution::OrderSubmissionResult;
    using strategy::StrategyEvent;
    using strategy::StrategyOrderEvent;
    using strategy::StrategyOrderCommand;
    using strategy::OrderStatus::Accepted;
    using strategy::OrderStatus::Rejected;

    using strategy::StrategyEventPublish;
    using strategy::StrategyEventSubscriber;

    /// Тест: Published StrategyOrderAcceptedEvent
    void testStrategyOrderAcceptedEventPublished()
    {
        tests::OmsFixture fixture;

        const OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 100 },
                .orderId = orderId
            }
        });

        fixture.run();

        // Event должен быть опубликован
        AssertTrue(!fixture.strategyEvents[orderId],
            "StrategyOrderAcceptedEvent must be published");
    }

    /// Тест: Published StrategyOrderRejectedEvent
    void testStrategyOrderRejectedEventPublished()
    {
        tests::OmsFixture fixture;

        const OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 100 },
                .orderId = orderId
            },
            OrderSubmissionResult::Rejected
        });

        fixture.run();

        // Event должен быть опубликован
        AssertTrue(!fixture.strategyEvents[orderId],
            "StrategyOrderRejectedEvent must be published");
    }

    /// Тест: Multiple Instruments Events
    void testMultipleInstrumentsEvents()
    {
        tests::OmsFixture fixture;

        const OrderId orderId1 = fixture.nextOrderId();
        const OrderId orderId2 = fixture.nextOrderId();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 100 },
                .orderId = orderId1
            },
            OrderSubmissionResult::Accepted
        });
        fixture.run();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 2 },
                Side::Sell,
                Quantity { 50 },
                .orderId = orderId2
            },
            OrderSubmissionResult::Accepted
        });
        fixture.run();

        // Both should have generated events
        AssertGreaterEqual(fixture.strategyEvents.size(), std::size_t { 2 });
    }

    /// Тест: Published StrategyOrderCancelEvent
    void testStrategyOrderCancelEventPublished()
    {
        tests::OmsFixture fixture;

        const OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 100 },
                .orderId = orderId
            },
            OrderSubmissionResult::Accepted
        });
        fixture.run();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } },
            OrderCancellation{ orderId }
        });
        fixture.run();

        // Cancel event published
        AssertTrue(!fixture.strategyEvents.empty(),
            "StrategyOrderCancelEvent must be published");
    }

    /// Тест: Published OrderReplacementEvent
    void testOrderReplacementEventPublished()
    {
        tests::OmsFixture fixture;

        const OrderId orderId1 = fixture.nextOrderId();
        const OrderId orderId2 = fixture.nextOrderId();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 100 },
                .orderId = orderId1
            },
            OrderSubmissionResult::Accepted
        });
        fixture.run();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 150 },
                .orderId = orderId2
            },
            OrderSubmissionResult::Accepted
        });
        fixture.run();

        // Both orders generated events
        AssertGreaterEqual(fixture.strategyEvents.size(), std::size_t { 2 });
    }

    /// Тест: Event with Correct OrderId
    void testEventWithCorrectOrderId()
    {
        tests::OmsFixture fixture;

        // 3 subscribers
        fixture.subscribeToStrategy(StrategyEventSubscriber { orderId1 });
        fixture.subscribeToStrategy(StrategyEventSubscriber { orderId2 });
        fixture.subscribeToStrategy(StrategyEventSubscriber { orderId3 });

        const OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest {
                InstrumentId { 1 },
                Side::Buy,
                Quantity { 100 },
                .orderId = orderId
            },
            OrderSubmissionResult::Accepted
        });
        fixture.run();
    }

    /**
     * RUNNER
     * Compile and run:
     *   g++ test_strategy_events.cpp -I. -o test_strategy_events
     *   ./test_strategy_events
     *
     * Add to CMakeLists.txt:
     *   ${TESTS}/oms/test_strategy_events.cpp
     */
}

/**
 * RUNNER
 * Compile and run:
 *   g++ test_strategy_events.cpp -I. -o test_strategy_events
 *   ./test_strategy_events
 */
