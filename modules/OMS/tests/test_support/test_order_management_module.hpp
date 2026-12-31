/**============================================================================
Name        : test_order_management_module.hpp
Created on  : 10.12.2026
Author      : Andrei Tokmakov
============================================================================**/

#pragma once

#include "order_management_module.hpp"

namespace trading::tests
{
    class TestOrderManagementModule
    {
    public:
        explicit TestOrderManagementModule(order_management::OrderManagementModule& oms) noexcept :
            orderManagementModule { oms }
        {
        }

        [[nodiscard]]
        const order_management::Order* findOrder(const OrderId orderId) const noexcept
        {
            const auto iterator = orderManagementModule.orders.find(orderId);
            if (iterator == orderManagementModule.orders.end()) {
                return nullptr;
            }

            return &iterator->second;
        }

        [[nodiscard]]
        std::size_t orderCount() const noexcept
        {
            return orderManagementModule.orders.size();
        }

        [[nodiscard]]
        OrderId nextOrderId() const noexcept
        {
            return orderManagementModule.nextOrderIdValue;
        }

        [[nodiscard]]
        bool isOrderOpen(const OrderId orderId) const noexcept
        {
            const order_management::Order* order = findOrder(orderId);
            return order != nullptr && order_management::OrderManagementModule::isOpen(*order);
        }

        [[nodiscard]]
        const position::Position* findPosition(const InstrumentId instrument) const noexcept
        {
            return orderManagementModule.positionManager.find(instrument);
        }

        void processStrategyCommand(const order_management::StrategyOrderCommand& command) const
        {
            orderManagementModule.process(command);
        }

        void processExecutionResult(const execution::ExecutionResult& result) const
        {
            orderManagementModule.process(result);
        }

    private:
        order_management::OrderManagementModule& orderManagementModule;
    };
}