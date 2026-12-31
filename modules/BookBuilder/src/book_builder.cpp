/**============================================================================
Name        : book_builder.cpp
Created on  : 16.08.2026
Author      : Andrei Tokmakov
Description : book_builder.cpp
============================================================================**/

#include "book_builder.hpp"

namespace trading::order_book
{
    BookBuilder::BookBuilder(const InstrumentId instrument_id,
                            OrderBook& order_book,
                            MarketEventDispatcher& event_dispatcher) noexcept :
        instrument { instrument_id },
        orderBook { order_book },
        eventDispatcher { event_dispatcher }
    {
    }

    BookBuilder::UpdateResult BookBuilder::applySnapshot(const Snapshot& snapshot) const
    {
        if (snapshot.instrument != instrument) {
            return UpdateResult::InvalidInstrument;
        }

        orderBook.setState(snapshot.sequence, snapshot.bids, snapshot.asks);
        return UpdateResult::Applied;
    }

    BookBuilder::UpdateResult BookBuilder::onBookUpdate(const BookUpdate& update) const
    {
        if (update.instrument != instrument) {
            return UpdateResult::InvalidInstrument;
        }

        const SequenceNumber sequence = orderBook.sequence();
        if (sequence >= update.sequenceRange.last) {
            //std::cout << "Updates Ignored  Range [" << update.sequenceRange.first << ", " << update.sequenceRange.last << "]\n";
            return UpdateResult::Ignored;
        }
        if (update.sequenceRange.first > sequence + 1) {
            return UpdateResult::SequenceGap;
        }
        if (!applyBookUpdate(update)) {
            return UpdateResult::Failed;
        }

        /*
        std::cout << "Updates applied [" << update.updates.size() << "] Range ["
                  << update.sequenceRange.first << ", " << update.sequenceRange.last << "]"
                  << " [Seq " << sequence << " ==> " << update.sequenceRange.last << std::endl;
        */

        orderBook.setSequence(update.sequenceRange.last);
        publishMarketEvent(update.sequenceRange.last, update.exchangeTimestamp);

        return UpdateResult::Applied;
    }

    bool BookBuilder::applyBookUpdate(const BookUpdate& update) const noexcept
    {
        return std::ranges::all_of(update.updates, [this](const PriceLevelUpdate& levelUpdate) {
            return orderBook.applyUpdate(levelUpdate);
        });
    }

    void BookBuilder::publishMarketEvent(const SequenceNumber sequence,
                                         const Timestamp exchangeTimestamp) const
    {
        const auto bestBid = orderBook.bestBid();
        const auto bestAsk = orderBook.bestAsk();

        eventDispatcher.onMarketEvent(MarketEvent {
            .instrument = instrument,
            .sequence = sequence,
            .exchangeTimestamp = exchangeTimestamp,
            .receiveTimestamp = Timestamp::now(),
            .bestBid = bestBid ? bestBid->price : Price {},
            .bestBidQuantity = bestBid ? bestBid->quantity : Quantity {},
            .bestAsk = bestAsk ? bestAsk->price : Price {},
            .bestAskQuantity = bestAsk ? bestAsk->quantity : Quantity {}
        });
    }
}
