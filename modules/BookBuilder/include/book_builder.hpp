/**============================================================================
Name        : book_builder.hpp
Created on  : 16.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : Order book builder.
============================================================================**/

#pragma once

#include "MarketData/snapshot.hpp"
#include "MarketData/book_update.hpp"
#include "MarketData/market_event.hpp"

#include "order_book.hpp"
#include "market_event_dispatcher.hpp"


namespace trading::order_book
{
    using market_data::Snapshot;
    using market_data::BookUpdate;
    using market_data::MarketEvent;
    using market_data::MarketEventDispatcher;

    class BookBuilder final
    {
    public:

        enum class UpdateResult: uint8_t
        {
            Applied,
            Ignored,
            InvalidInstrument,
            SequenceGap,
            InvalidSnapshot,
            Failed
        };

    public:
        BookBuilder(InstrumentId instrument_id,
                    OrderBook& order_book,
                    MarketEventDispatcher& event_dispatcher) noexcept;

        [[nodiscard]]
        UpdateResult applySnapshot(const Snapshot& snapshot) const;

        [[nodiscard]]
        UpdateResult onBookUpdate(const BookUpdate& update) const;

    private:

        [[nodiscard]]
        bool applyBookUpdate(const BookUpdate& update) const noexcept;

        void publishMarketEvent(SequenceNumber sequence,
                                Timestamp exchangeTimestamp) const;

        InstrumentId instrument;
        OrderBook& orderBook;
        MarketEventDispatcher& eventDispatcher;
    };
}
