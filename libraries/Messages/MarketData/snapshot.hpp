/**============================================================================
Name        : snapshot.hpp
Created on  : 22.08.2026
Author      : Andrei Tokmakov
Description : Order book snapshot.
============================================================================**/

#pragma once

#include "book_level.hpp"
#include "timestamp.hpp"
#include "types.hpp"

namespace trading::market_data
{
    struct Snapshot
    {
        using OrderBookLevels = std::vector<BookLevel>;

        InstrumentId instrument {};
        SequenceNumber sequence {};
        Timestamp exchangeTimestamp {};

        OrderBookLevels bids;
        OrderBookLevels asks;
    };
}
