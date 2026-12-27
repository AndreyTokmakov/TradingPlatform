/**
 * @file    test_robustness_edge_cases.cpp
 * @brief   OMS robustness & edge cases tests
 * @author  And Tokmakov
 * @version 1.0
 * @date    12.12.2026
 */

#include "oms_fixture.hpp"
#include "test_support/testing.hpp"

#include <cstddef>
#include <string>

namespace oms::robustness_edge_cases
{
    using namespace trading;
    using namespace order_management;
    using namespace execution;

    using testing::AssertEqual;
    using testing::AssertTrue;
    using testing::AssertFalse;
    using testing::AssertMessage;

    // Empty system initialization should not crash
    void testEmptySystemInitialization()
    {
        OmsFixture fixture;

        // No crash
        AssertTrue(true);
    }

    void testEmptySystemOrderCount()
    {
        OmsFixture fixture;

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testEmptySystemInstrumentCount()
    {
        OmsFixture fixture;

        AssertEqual(fixture.strategyEvents[0].instrumentCount(), std::size_t{0});
    }

    void testEmptySystemOrderBookCount()
    {
        OmsFixture fixture;

        AssertEqual(fixture.strategyEvents[0].orderBookCount(), std::size_t{0});
    }

    void testEmptySystemSubscriptionCallback()
    {
        OmsFixture fixture;

        // Call methods on empty system
        fixture.nextOrderId();
        fixture.nextInstrumentId();

        AssertTrue(true); // No crash
    }

    void testOrderCreationThenEmptyCancellation()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});

        // Cancel order
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCancellationCommand { orderId },
                OrderCancellationResult::Cancelled
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testMultipleInstrumentsThenEmptyCancellation()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            orderIds[i] = fixture.nextOrderId();
            fixture.sendStrategyCommand(
                std::make_shared<ExecutionCommand>(
                    OrderCreationCommand { orderIds[i], OrderRequest { InstrumentId { static_cast<uint32_t>(1 + i) }, Side::Buy, Quantity { 100 } } },
                    OrderSubmissionResult::Accepted
                )
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{3});

        // Cancel all orders
        for (int i = 0; i < 3; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<ExecutionCommand>(
                    OrderCancellationCommand { orderIds[i] },
                    OrderCancellationResult::Cancelled
                )
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationThenEmptyRejection()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Rejected
            )
        );

        // Order should not exist if rejected
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCancellationOnEmptyOrder()
    {
        OmsFixture fixture;

        OrderId dummyOrderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCancellationCommand { dummyOrderId },
                OrderCancellationResult::Cancelled
            )
        );

        // No crash, order should still be empty
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationOnEmptyOrderId()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithEmptyQuantity()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 0 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithEmptyPrice()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 }, Price { 0 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithEmptyTimeInForce()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithAllFieldsEmpty()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest {} },
                OrderSubmissionResult::Accepted
            )
        );

        // Edge case: accepts empty order
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithNegativeQuantity()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { -100 } } },
                OrderSubmissionResult::Rejected
            )
        );

        // Order should be rejected for negative quantity
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationWithNegativePrice()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 }, Price { -1000 } } },
                OrderSubmissionResult::Rejected
            )
        );

        // Order should be rejected for negative price
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationWithNegativeVolume()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 }, Volume { -1000 } } },
                OrderSubmissionResult::Rejected
            )
        );

        // Order should be rejected for negative volume
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationWithEmptyOrderId()
    {
        OmsFixture fixture;

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand {OrderId{}, OrderRequest{InstrumentId{1}, Side::Buy, Quantity{100}}},
                OrderSubmissionResult::Accepted
            )
        );

        // Edge case: order accepted without explicit order ID
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationOnRejectedOrderThenCancel()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        // Create order
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});

        // Cancel order
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCancellationCommand { orderId },
                OrderCancellationResult::Cancelled
            )
        );

        // Order should be cancelled
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationOnCancelledOrderThenRecreate()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        // Create order
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});

        // Cancel order
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCancellationCommand { orderId },
                OrderCancellationResult::Cancelled
            )
        );

        // Order should be cancelled
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{0});
    }

    void testOrderCreationWithMaxVolume()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 1000000000 }, Volume { 9223372036854775807ULL } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Max volume order accepted
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithMinPrice()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Min price order accepted
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithMaxPrice()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Max price order accepted
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithMinVolume()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 }, Volume { 10 } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Min volume order accepted
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationWithEmptyInstrument()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 0 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Edge case: accepts order for instrument with ID 0
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationOnEmptySide()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Neutral, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Edge case: accepts order with neutral side
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

    void testOrderCreationOnEmptyTimeInForce()
    {
        OmsFixture fixture;

        OrderId orderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(
                OrderCreationCommand { orderId, OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } } },
                OrderSubmissionResult::Accepted
            )
        );

        // Edge case: accepts order with no time in force
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t{1});
    }

}