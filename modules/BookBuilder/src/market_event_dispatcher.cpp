/**============================================================================
Name        : market_event_dispatcher.cpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Description : Dispatches MarketEvents to independent pipeline consumers.
============================================================================**/

#include "market_event_dispatcher.hpp"

namespace trading::market_data
{
    MarketEventDispatcher::MarketEventDispatcher(common::Queue<MarketEvent>& strategy_queue,
                                                 common::Queue<recording::RecordingEvent>& recording_event_queue) noexcept:
        strategyQueue { strategy_queue },
        recordingEventQueue { recording_event_queue }
    {
    }

    void MarketEventDispatcher::onMarketEvent(const MarketEvent& event) const
    {
        strategyQueue.push(event);
        recordingEventQueue.push(event);
    }
}