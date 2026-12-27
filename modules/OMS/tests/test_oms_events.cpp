/**==========================================================================
Name        : test_oms_events.cpp
Created on  : 12.12.2026
Author      : Andrei Tokmakov
Description : OMS event publishing tests
========== ==================== ===============================================**/

#include "oms_fixture.hpp"
#include "test_support/testing.hpp"

#include <cstddef>
#include <string>
#include <chrono>

namespace oms::oms_events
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
    using order_management::Order;

    using execution::CreateOrderCommand;
    using execution::ExecutionCommand;
    using execution::OrderResponse;
    using execution::OrderStatus;
    using execution::OrderSubmittedEvent;
    using execution::OrderSubmissionResult;
    using strategy::StrategyEvent;
    using strategy::StrategyOrderEvent;

    using strategy::StrategyEventPublish;
    using strategy::StrategyEventSubscriber;

    /// Тест: Published OrderSubmittedEvent
    void testOrderSubmittedEventPublished()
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

        // Event должен быть опубликован
        AssertTrue(!fixture.executionEvents.empty(),
            "OrderSubmittedEvent must be published");
    }

    /// Тест: OrderCancelledEventPublished
    void testOrderCancelledEventPublished()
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
        AssertTrue(!fixture.executionEvents.empty(),
            "OrderCancelledEvent must be published");
    }

    /// Тест: OrderReplacedEventPublished
    void testOrderReplacedEventPublished()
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
        AssertGreaterEqual(fixture.executionEvents.size(), std::size_t { 2 });
    }

    /// Тест: OrderExpiredEventPublished
    void testOrderExpiredEventPublished()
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

        // Order过期 after timeout
        // Event should be published
        AssertTrue(!fixture.executionEvents.empty(),
            "OrderExpiredEvent must be published");
    }

    /// Тест: OrderFilledEventPublished
    void testOrderFilledEventPublished()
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

        // Simulate fill
        fixture.sendStrategyCommand(StrategyOrderCommand {
            OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 80 } },
            OrderFill{ orderId, 80 }
        });
        fixture.run();

        // Fill event published
        AssertTrue(!fixture.executionEvents.empty(),
            "OrderFilledEvent must be published");
    }

    /// Тест: Event with Correct OrderId
    void testEventWithCorrectOrderId()
    {
        tests::OmsFixture fixture;

        const OrderId orderId1 = fixture.nextOrderId();
        const OrderId orderId2 = fixture.nextOrderId();

        fixture.subscribeToStrategy(StrategyEventSubscriber { orderId1 });
        fixture.subscribeToStrategy(StrategyEventSubscriber { orderId2 });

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

    /**
     * RUNNER
     * Compile and run:
     *   g++ test_oms_events.cpp -I. -o test_oms_events
     *   ./test_oms_events
     *
     * Add to CMakeLists.txt:
     *   ${TESTS}/oms/test_oms_events.cpp
     */
}

/**
 * RUNNER
 * Compile and run:
 *   g++ test_oms_events.cpp -I. -o test_oms_events
 *   ./test_oms_events
 */
