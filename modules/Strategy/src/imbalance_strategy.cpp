/**============================================================================
Name        : imbalance_strategy.cpp
Created on  : 21.08.2026
Author      : Andrei Tokmakov
Description : Order book imbalance trading strategy implementation.
============================================================================**/

#include "imbalance_strategy.hpp"

namespace trading::strategy
{
    ImbalanceStrategy::ImbalanceStrategy(const Value thresholdNumerator,
                                         const Value thresholdDenominator) noexcept :
        thresholdNumerator { thresholdNumerator },
        thresholdDenominator { thresholdDenominator }
    {
    }

    Signal ImbalanceStrategy::evaluate(const market_data::MarketEvent& event) const
    {
        using BigInt = __int128;
        const BigInt bidQuantity = event.bestBidQuantity.raw();
        const BigInt askQuantity = event.bestAskQuantity.raw();
        const BigInt totalQuantity = bidQuantity + askQuantity;

        if (totalQuantity <= 0)
            return Signal::None;

        const BigInt difference = bidQuantity - askQuantity;
        if (difference > 0)
        {
            const BigInt lhs = difference * thresholdDenominator;
            const BigInt rhs = totalQuantity * thresholdNumerator;

            if (lhs >= rhs)
                return Signal::Buy;
        }
        else if (difference < 0)
        {
            const BigInt absoluteDifference = -difference;
            const BigInt lhs = absoluteDifference * thresholdDenominator;
            const BigInt rhs = totalQuantity * thresholdNumerator;

            if (lhs >= rhs)
                return Signal::Sell;
        }

        return Signal::None;
    }
}