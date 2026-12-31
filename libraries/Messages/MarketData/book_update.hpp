/**============================================================================
Name        : book_update.hpp
Created on  : 15.08.2026
Author      : Andrei Tokmakov
Description : Normalized market data update containing one or more order book level changes.
============================================================================**/

#pragma once

#include "timestamp.hpp"
#include "sequence_range.hpp"
#include "book_level_update.hpp"

namespace trading::market_data
{
    struct BookUpdate
    {
        InstrumentId instrument { 0 };
        SequenceRange sequenceRange { 0 };
        Timestamp exchangeTimestamp {};
        std::vector<PriceLevelUpdate> updates;

        void clear()
        {
            instrument = InstrumentId{ 0 };
            sequenceRange = SequenceRange { .first = 0, .last = 0 };
            exchangeTimestamp = Timestamp { 0 };
            updates.clear();
        }

        [[nodiscard]]
        bool empty() const noexcept {
            return updates.empty();
        }
    };
}
