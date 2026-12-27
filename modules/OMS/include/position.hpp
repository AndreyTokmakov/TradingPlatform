/**============================================================================
Name        : position.hpp
Created on  : 18.08.2026
Author      : Andrei Tokmakov
Description : Position state for a single trading instrument.
============================================================================**/

#pragma once

#include "price.hpp"
#include "types.hpp"
#include "quantity.hpp"

namespace trading::position
{
    class Position
    {
    public:
        constexpr Position() noexcept = default;

        explicit constexpr Position(const InstrumentId instrumentId) noexcept :
            instrument { instrumentId }
        {
        }

        [[nodiscard]]
        constexpr InstrumentId instrumentId() const noexcept {
            return instrument;
        }

        [[nodiscard]]
        constexpr Quantity quantity() const noexcept
        {
            return currentQuantity;
        }

        [[nodiscard]]
        constexpr Price averagePrice() const noexcept {
            return averageEntryPrice;
        }

        [[nodiscard]]
        constexpr Price realizedPnl() const noexcept {
            return realizedPnL;
        }

        [[nodiscard]]
        constexpr bool isLong() const noexcept {
            return currentQuantity.isPositive();
        }

        [[nodiscard]]
        constexpr bool isShort() const noexcept {
            return currentQuantity.isNegative();
        }

        [[nodiscard]]
        constexpr bool isFlat() const noexcept {
            return currentQuantity.isZero();
        }

        void applyTrade(Side side, Price price, Quantity quantity) noexcept;

    private:
        InstrumentId instrument { 0 };
        Quantity currentQuantity {};
        Price averageEntryPrice {};
        Price realizedPnL {};
    };
}
