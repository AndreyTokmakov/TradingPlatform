/**============================================================================
Name        : strategy.hpp
Created on  : 21.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : Trading strategy interface.
============================================================================**/

#pragma once

#include "signal.hpp"
#include "MarketData/market_event.hpp"

namespace trading::strategy
{
    struct IStrategy
    {
        virtual ~IStrategy() = default;

        [[nodiscard]]
        virtual Signal evaluate(const market_data::MarketEvent& event) const = 0;
    };
}
