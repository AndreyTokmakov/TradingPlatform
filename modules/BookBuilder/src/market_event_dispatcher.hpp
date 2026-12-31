/**============================================================================
Name        : market_event_dispatcher.hpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Version     : 1.0
Copyright   : Your copyright notice
Description : Dispatches MarketEvents to independent pipeline consumers.
============================================================================**/

#pragma once

#include "MarketData/market_event.hpp"
#include "Recording/recording_event.hpp"
#include "common.hpp"


namespace trading::market_data
{
    class MarketEventDispatcher final
    {
    public:
        MarketEventDispatcher(common::Queue<MarketEvent>& strategy_queue,
                              common::Queue<recording::RecordingEvent>& recording_event_queue) noexcept;

        void onMarketEvent(const MarketEvent& event) const;

    private:
        common::Queue<MarketEvent>& strategyQueue;
        common::Queue<recording::RecordingEvent>& recordingEventQueue;
    };
}
