/**============================================================================
Name        : strategy_executor.hpp
Created on  : 21.08.2026
Author      : Andrei Tokmakov
Description : Strategy signal execution component.
============================================================================**/

#pragma once

#include "signal.hpp"
#include "types.hpp"
#include "quantity.hpp"
#include "common.hpp"

#include "MarketData/market_event.hpp"
#include "execution/model/execution_work_item.hpp"


namespace trading::strategy
{
    class StrategyExecutor final
    {
    public:
        StrategyExecutor(common::Queue<execution::ExecutionWorkItem>& executionQueue,
                         Quantity orderQuantity) noexcept;

        void execute(Signal signal, const market_data::MarketEvent& event) const;

    private:
        common::Queue<execution::ExecutionWorkItem>& executionQueue;
        Quantity orderQuantity;
    };
}
