/**============================================================================
Name        : book_builder_module.hpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Description : Processes market-data book updates on the BookBuilder thread.
============================================================================**/

#pragma once

#include "common.hpp"
#include "worker.hpp"
#include "logger.hpp"
#include "config.hpp"
#include "metrics_collector.hpp"

#include "MarketData/book_update.hpp"
#include "MarketData/book_level_update.hpp"
#include "MarketData/snapshot.hpp"
#include "MarketData/book_update.hpp"
#include "MarketData/market_event.hpp"

#include "order_book.hpp"
#include "book_builder.hpp"
#include "market_event_dispatcher.hpp"


namespace trading::order_book
{
    using market_data::BookUpdate;
    using market_data::MarketEvent;
    // using market_data::ISnapshotProvider;
    using market_data::MarketEventDispatcher;

    class BookBuilderModule final: public common::Worker<BookBuilderModule>
    {
    public:
        BookBuilderModule(const config::Config& config,
                          common::CVQueue<BookUpdate>& book_update_queue,
                          common::CVQueue<MarketEvent>& strategy_event_queue,
                          common::CVQueue<recording::RecordingEvent>& recording_queue) noexcept;

    private:
        friend struct Worker;
        void run();

    private:

        config::OrderBookConfig bookConfig;
        common::CVQueue<BookUpdate>& bookUpdateQueue;

        OrderBook orderBook;
        MarketEventDispatcher marketEventDispatcher;
        BookBuilder bookBuilder;
        // std::unique_ptr<ISnapshotProvider> snapshotProvider;

        std::shared_ptr<logging::ILogger> logger;
        static inline thread_local metrics::Metrics& metrics = metrics::MetricsCollector::getCollector().getThreadLocalMetrics();
    };
}