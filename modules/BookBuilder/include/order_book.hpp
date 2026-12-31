/**============================================================================
Name        : order_book.hpp
Created on  : 15.08.2026
Author      : Andrei Tokmakov
Description : Order book state.
              OrderBook stores current bid/ask levels and applies market-data
              updates. It does not know about snapshots or market-data sources.
============================================================================**/

#pragma once

#include "MarketData/book_level.hpp"
#include "MarketData/book_update.hpp"
#include "price.hpp"
#include "quantity.hpp"

#include <flat_map>
#include <optional>

namespace trading::order_book
{
    using market_data::PriceLevelUpdate;
    using market_data::BookLevel;

    class OrderBook
    {
    public:
        using Levels    = std::vector<BookLevel>;
        using BidLevels = std::flat_map<Price, Quantity, std::greater<>>;
        using AskLevels = std::flat_map<Price, Quantity, std::less<>>;
        using size_type = size_t;

        static constexpr size_type DefaultDepthValue { 500 };

        explicit OrderBook(const size_type depth = DefaultDepthValue) noexcept :
            depthValue { depth }
        {
        }

        OrderBook(const OrderBook&) = default;
        OrderBook& operator=(const OrderBook&) = default;

        OrderBook(OrderBook&&) noexcept = default;
        OrderBook& operator=(OrderBook&&) noexcept = default;

        void clear() noexcept;

        void setState(SequenceNumber sequence,
                      const Levels& snapBids,
                      const Levels& snapAsks);

        [[nodiscard]]
        bool applyUpdate(const PriceLevelUpdate& levelUpdate) noexcept;

        [[nodiscard]]
        SequenceNumber sequence() const noexcept;

        void setSequence(SequenceNumber sequence) noexcept;

        [[nodiscard]]
        std::optional<BookLevel> bestBid() const;

        [[nodiscard]]
        std::optional<BookLevel> bestAsk() const;

        [[nodiscard]]
        Quantity bidVolume(Price price) const noexcept;

        [[nodiscard]]
        Quantity askVolume(Price price) const noexcept;

        [[nodiscard]]
        size_type bidSize() const noexcept;

        [[nodiscard]]
        size_type askSize() const noexcept;

    private:

        size_type depthValue { 0 };
        SequenceNumber sequenceNumber { 0 };

        BidLevels bids;
        AskLevels asks;
    };
}
