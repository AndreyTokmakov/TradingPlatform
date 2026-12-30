/**============================================================================
Name        : strategy_module.hpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Description : Executes strategy processing on the strategy thread.
============================================================================**/

#pragma once

#include "MarketData/market_event.hpp"
#include "config.hpp"
#include "imbalance_strategy.hpp"
#include "common.hpp"
#include "strategy_executor.hpp"


namespace trading::strategy
{
    class StrategyModule final: public common::Worker<StrategyModule>
    {
    public:
        StrategyModule(const config::StrategyConfig& strategyConfig,
                       common::Queue<market_data::MarketEvent>& strategyEventQueue,
                       common::Queue<execution::ExecutionWorkItem>& executionQueue);

    private:
        friend struct Worker;
        void run() const;

    private:

        ImbalanceStrategy strategy;
        StrategyExecutor executor;

        common::Queue<market_data::MarketEvent>& marketEventQueue;
        common::Queue<execution::ExecutionWorkItem>& executionQueue;
    };
}
