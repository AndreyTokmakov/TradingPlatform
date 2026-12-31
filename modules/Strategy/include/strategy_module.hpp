/**============================================================================
Name        : strategy_module.hpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Description : Executes strategy processing on the strategy thread.
============================================================================**/

#pragma once

#include "common.hpp"
#include "worker.hpp"
#include "logger.hpp"
#include "config.hpp"

#include "MarketData/market_event.hpp"
#include "Strategy/strategy_event.hpp"
#include "Strategy/strategy_order_command.hpp"
#include "../src/imbalance_strategy.hpp"

namespace trading::strategy
{
    class StrategyModule final: public common::Worker<StrategyModule>
    {
    public:
        StrategyModule(const config::StrategyConfig& strategyConfig,
                       common::CVQueue<market_data::MarketEvent>& queueMarketEvents,
                       common::CVQueue<strategy::StrategyEvent>& queueStrategyEvents,
                       common::CVQueue<order_management::StrategyOrderCommand>& queueOrderCmd);

    private:
        friend struct Worker;

        void run() const;

        void process(const market_data::MarketEvent& marketEvent) const;
        void process(const strategy::StrategyEvent& omsStrategyEvent) const;

        void execute(Signal signal, const market_data::MarketEvent& event) const;

    private:

        static constexpr size_t marketEventsBatchSize = 8;
        static constexpr size_t omsStrategyEventsBatchSize = 2;

    private:

        ImbalanceStrategy strategy;

        /** From BookBuilder --> Strategy Module **/
        common::CVQueue<market_data::MarketEvent>& marketEventsQueue;

        /** Common event type used for communication from OMS --> Strategy Module **/
        common::CVQueue<strategy::StrategyEvent>& strategyEventsQueue;

        /** From Strategy Module --> OMS **/
        common::CVQueue<order_management::StrategyOrderCommand>& executionCommandQueue;
    };
}
