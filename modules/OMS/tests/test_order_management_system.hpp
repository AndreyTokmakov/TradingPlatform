/**============================================================================
Name        : test_order_management_system.hpp
Created on  : 10.12.2026
Author      : Andrei Tokmakov
============================================================================**/

#pragma once

#include "order_management_system.hpp"

namespace trading::tests
{
    class TestOrderManagementSystem
    {
    public:
        explicit TestOrderManagementSystem(order_management::OrderManagementSystem& oms) noexcept :
            orderManagementSystem { oms }
        {
        }

        [[nodiscard]]
        const order_management::Order* findOrder(const OrderId orderId) const noexcept
        {
            const auto iterator = orderManagementSystem.orders.find(orderId);
            if (iterator == orderManagementSystem.orders.end()) {
                return nullptr;
            }

            return &iterator->second;
        }

        [[nodiscard]]
        std::size_t orderCount() const noexcept
        {
            return orderManagementSystem.orders.size();
        }

        [[nodiscard]]
        OrderId nextOrderId() const noexcept
        {
            return orderManagementSystem.nextOrderIdValue;
        }

        [[nodiscard]]
        bool isOrderOpen(const OrderId orderId) const noexcept
        {
            const order_management::Order* order = findOrder(orderId);
            return order != nullptr && order_management::OrderManagementSystem::isOpen(*order);
        }

        [[nodiscard]]
        const position::Position* findPosition(const InstrumentId instrument) const noexcept
        {
            return orderManagementSystem.positionManager.find(instrument);
        }

        void processStrategyCommand(const order_management::StrategyOrderCommand& command) const
        {
            orderManagementSystem.process(command);
        }

        void processExecutionResult(const execution::ExecutionResult& result) const
        {
            orderManagementSystem.process(result);
        }

    private:
        order_management::OrderManagementSystem& orderManagementSystem;
    };
}