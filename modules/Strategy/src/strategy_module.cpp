/**============================================================================
Name        : strategy_module.cpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Description : Executes strategy processing on the strategy thread.
============================================================================**/

#include "strategy_module.hpp"

namespace trading::strategy
{
    StrategyModule::StrategyModule(const config::StrategyConfig& strategyConfig,
                                   common::CVQueue<market_data::MarketEvent>& queueMarketEvents,
                                   common::CVQueue<strategy::StrategyEvent>& queueStrategyEvents,
                                   common::CVQueue<order_management::StrategyOrderCommand>& queueOrderCmd):
        strategy {
            strategyConfig.thresholdNumerator,
            strategyConfig.thresholdDenominator
        },
        marketEventsQueue { queueMarketEvents },
        strategyEventsQueue { queueStrategyEvents },
        executionCommandQueue { queueOrderCmd }
    {
    }

    void StrategyModule::run() const
    {
        market_data::MarketEvent marketEvent {};
        strategy::StrategyEvent omsStrategyEvent {};

        uint32_t processed = 0;
        while (true)
        {
            processed = 0;
            for (size_t i = 0; i < marketEventsBatchSize; ++i)
            {
                if (!marketEventsQueue.waitPop(marketEvent))
                    break;
                process(marketEvent);
                ++processed;
            }

            for (size_t i = 0; i < omsStrategyEventsBatchSize; ++i)
            {
                if (!strategyEventsQueue.tryPop(omsStrategyEvent))
                    break;
                process(omsStrategyEvent);
                ++processed;
            }

            if (0 == processed && marketEventsQueue.isClosed() && marketEventsQueue.empty()
                           && strategyEventsQueue.isClosed() && strategyEventsQueue.empty())
            {
                break;
            }
        }
    }

    void StrategyModule::process(const market_data::MarketEvent& marketEvent) const
    {
        const Signal signal = strategy.evaluate(marketEvent);
        execute(signal, marketEvent);

        /*
        const StrategyExecutionResult result = executor.execute(signal, marketEvent);
        if (!result) {
            // TODO: log / metrics / risk event.
            continue;
        }
        if (!result->has_value())
            continue;
        // TODO: order-created event / metrics.
        */
    }

    void StrategyModule::process(const strategy::StrategyEvent& omsStrategyEvent) const
    {

    }

    void StrategyModule::execute(const Signal signal,
                                 const market_data::MarketEvent& event) const
    {
        // TODO: Откуда брать значение
        static constexpr Quantity orderQuantity = Quantity {1};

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

        executionCommandQueue.push(request);
    }
}