/**============================================================================
Name        : imbalance_strategy.hpp
Created on  : 21.08.2026
Author      : Andrei Tokmakov
Description : Order book imbalance trading strategy.
============================================================================**/

#pragma once

#include "strategy.hpp"

namespace trading::strategy
{
    class ImbalanceStrategy final : public IStrategy
    {
    public:
        using Value = int64_t;

        static constexpr Value DefaultThresholdNumerator { 7 };
        static constexpr Value DefaultThresholdDenominator { 10 };

        explicit ImbalanceStrategy(Value thresholdNumerator = DefaultThresholdNumerator,
                                   Value thresholdDenominator = DefaultThresholdDenominator) noexcept;

        [[nodiscard]]
        Signal evaluate(const market_data::MarketEvent& event) const override;

    private:
        Value thresholdNumerator;
        Value thresholdDenominator;
    };
}
