/**============================================================================
Name        : market_event.hpp
Created on  : 15.08.2026
Author      : Andrei Tokmakov
Description : Market data event representing the current top-of-book state.
============================================================================**/

#pragma once

#include "price.hpp"
#include "quantity.hpp"
#include "timestamp.hpp"
#include "types.hpp"

namespace trading::market_data
{
    struct MarketEvent
    {
        InstrumentId instrument { 0 };
        SequenceNumber sequence { 0 };
        Timestamp exchangeTimestamp {};
        Timestamp receiveTimestamp {};
        Price bestBid {};
        Quantity bestBidQuantity {};
        Price bestAsk {};
        Quantity bestAskQuantity {};
    };
}
