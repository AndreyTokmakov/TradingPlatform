/**===========================================================================================
Name        : test_mass_operations.cpp
Created on  : 12.12.2026  And Tokmakov
Version     : 1.0
Description : OMS mass operations tests
=============================================================================================**/

#include "oms_fixture.hpp"
#include "test_support/testing.hpp"

#include <cstddef>
#include <string>

namespace oms::mass_operations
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

    using execution::CreateOrderCommand;
    using execution::OrderCancellationCommand;

    using order_management::OrderManagementSystem;

    // Empty OrderManagementSystem with mass operations should not crash
    void testEmptySystemCancellation()
    {
        OmsFixture fixture;

        const OrderId dummyOrderId = fixture.nextOrderId();
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(OrderCancellationCommand { dummyOrderId }, OrderResponse {
                .status = OrderStatus::Cancelled
            })
        );

        // No crash
        AssertTrue(true);
    }

    void testCancelAllOrdersMassOperation()
    {
        OmsFixture fixture;

        OrderId orderIds[5];
        for (int i = 0; i < 5; ++i) {
            orderIds[i] = fixture.nextOrderId();

            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(orderIds[i],
                    OrderRequest { InstrumentId { static_cast<uint32_t>(1 + i) },
                        Side::Buy, Quantity { 100+i }, .orderId = orderIds[i] },
                    OrderSubmissionResult::Accepted)
            );
        }

        // All 5 orders exist
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 5 });

        // Cancel all orders (simulated)
        for (int i = 0; i < 5; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<ExecutionCommand>(OrderCancellationCommand { orderIds[i] }, OrderResponse {
                    .status = OrderStatus::Cancelled
                })
            );
        }

        // All orders cancelled
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 0 });
    }

    void testMassOrdersDifferentInstruments()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            const InstrumentId instId{i};

            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { instId, Side::Buy, Quantity { 100 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        // Three orders for different instruments
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassSameInstrumentOrders()
    {
        OmsFixture fixture;

        OrderId orderIds[4];
        for (int i = 0; i < 4; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 50 + i*10 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        // Four orders for same instrument
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 4 });
    }

    void testMixBuyAndSellMassOperation()
    {
        OmsFixture fixture;

        OrderId orderIds[4];
        Side sides[4] = { Side::Buy, Side::Sell, Side::Buy, Side::Sell };

        for (int i = 0; i < 4; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { static_cast<uint32_t>(1 + i) },
                        sides[i], Quantity { 100 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        // Mixed buy and sell orders
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 4 });
    }

    void testMassOrderCancellationPreservesOrderCount()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            orderIds[i] = fixture.nextOrderId();

            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(orderIds[i],
                    OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 }, .orderId = orderIds[i] },
                    OrderSubmissionResult::Accepted)
            );
        }

        // Three orders exist
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });

        // Cancel one order (simulated)
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(OrderCancellationCommand { orderIds[1] }, OrderResponse {
                .status = OrderStatus::Cancelled
            })
        );

        // Should have 2 orders left
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 2 });
    }

    void testMassOrderCreationInstrumentRange()
    {
        OmsFixture fixture;

        OrderId orderIds[5];
        for (int i = 0; i < 5; ++i) {
            const InstrumentId instId{id32_{ (1 << 32) + i }};

            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { instId, Side::Buy, Quantity { 100 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        // Five orders for instruments with high IDs
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 5 });
    }

    void testMassOrderSmallQuantity()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { i + 1 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassOrderLargeQuantity()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 10000 + i*1000 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassOrderMixedQuantity()
    {
        OmsFixture fixture;

        OrderId orderIds[4];
        for (int i = 0; i < 4; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 + i*10 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 4 });
    }

    void testMassOrderWithPrice()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest {
                        .instrumentId = InstrumentId { i + 1 },
                        .side = Side::Buy,
                        .quantity = Quantity { 100 },
                        .price = Price { 10.0 + i }
                    },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassOrderWithZeroPrice()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest {
                        .instrumentId = InstrumentId { i + 1 },
                        .side = Side::Buy,
                        .quantity = Quantity { 100 },
                        .price = Price { 0 }
                    },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassOrderWithPriceLimit()
    {
        OmsFixture fixture;

        OrderId orderIds[3];
        for (int i = 0; i < 3; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest {
                        .instrumentId = InstrumentId { i + 1 },
                        .side = Side::Buy,
                        .quantity = Quantity { 100 },
                        .price = Price { 1000 + i*10 },
                        .timeInForce = TimeInForce::Ioc
                    },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassOrderCountAfterMultipleOperations()
    {
        OmsFixture fixture;

        OrderId orderIds[10];
        for (int i = 0; i < 10; ++i) {
            orderIds[i] = fixture.nextOrderId();

            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(orderIds[i],
                    OrderRequest { InstrumentId { i + 1 }, Side::Buy, Quantity { 100 }, .orderId = orderIds[i] },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 10 });
    }

    void testMassOrderDifferentInstrumentsCount()
    {
        OmsFixture fixture;

        OrderId orderIds[5];
        for (int i = 0; i < 5; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { i + 1 }, Side::Buy, Quantity { 100 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        // Five orders for five different instruments
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 5 });
    }

    void testMassOrderDuplicateInstrument()
    {
        OmsFixture fixture;

        OrderId orderIds[5];
        for (int i = 0; i < 5; ++i) {
            // Create orders for same instrument (order 1)
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest { InstrumentId { 1 }, Side::Buy, Quantity { 100 } },
                    OrderSubmissionResult::Accepted)
            );
        }

        // All five orders exist
        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 5 });
    }

    void testMassOrderCreationThenCancellation()
    {
        OmsFixture fixture;

        OrderId orderIds[5];
        for (int i = 0; i < 5; ++i) {
            orderIds[i] = fixture.nextOrderId();
            
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(orderIds[i],
                    OrderRequest { InstrumentId { i + 1 }, Side::Buy, Quantity { 100 }, .orderId = orderIds[i] },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 5 });

        // Cancel some orders
        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(OrderCancellationCommand { orderIds[0] }, OrderResponse {
                .status = OrderStatus::Cancelled
            })
        );

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(OrderCancellationCommand { orderIds[4] }, OrderResponse {
                .status = OrderStatus::Cancelled
            })
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 3 });
    }

    void testMassOrderCancellationEmptyOrder()
    {
        OmsFixture fixture;

        const OrderId dummyOrderId = fixture.nextOrderId();

        fixture.sendStrategyCommand(
            std::make_shared<ExecutionCommand>(OrderCancellationCommand { dummyOrderId }, OrderResponse {
                .status = OrderStatus::Cancelled
            })
        );

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 0 });
    }

    void testMassOrderMixedTimeInForce()
    {
        OmsFixture fixture;

        OrderId orderIds[4];
        TimeInForce tifs[4] = { TimeInForce::Day, TimeInForce::Gtc, TimeInForce::Ioc, TimeInForce::Fok };

        for (int i = 0; i < 4; ++i) {
            fixture.sendStrategyCommand(
                std::make_shared<CreateOrderCommand>(fixture.nextOrderId(),
                    OrderRequest {
                        .instrumentId = InstrumentId { i + 1 },
                        .side = Side::Buy,
                        .quantity = Quantity { 100 },
                        .timeInForce = tifs[i]
                    },
                    OrderSubmissionResult::Accepted)
            );
        }

        AssertEqual(fixture.strategyEvents[0].orderCount(), std::size_t { 4 });
    }

    TEST_GROUP(MASS_OPERATIONS)
    {

    }

}
