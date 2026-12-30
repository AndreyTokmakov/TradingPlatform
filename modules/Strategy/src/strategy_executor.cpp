/**============================================================================
Name        : strategy_executor.cpp
Created on  : 21.08.2026
Author      : Andrei Tokmakov
Description : Strategy signal execution component implementation.
============================================================================**/

#include "strategy_executor.hpp"
#include "price.hpp"


namespace trading::strategy
{
    StrategyExecutor::StrategyExecutor(common::Queue<execution::ExecutionWorkItem>& executionQueue,
                                       const Quantity orderQuantity) noexcept :
        executionQueue { executionQueue },
        orderQuantity { orderQuantity }
    {
    }

    void StrategyExecutor::execute(const Signal signal,
                                   const market_data::MarketEvent& event) const
    {
        if (signal == Signal::None)
            return;

        const Side side = signal == Signal::Buy ? Side::Buy : Side::Sell;
        const Price price = signal == Signal::Buy ? event.bestAsk : event.bestBid;
        const order_management::OrderRequest request {
            .instrument = event.instrument,
            .side = side,
            .type = OrderType::Limit,
            .price = price,
            .quantity = orderQuantity
        };

        executionQueue.push(request);
    }
}
