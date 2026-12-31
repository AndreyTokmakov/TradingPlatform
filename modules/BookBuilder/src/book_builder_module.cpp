/**============================================================================
Name        : book_builder_module.cpp
Created on  : 25.08.2026
Author      : Andrei Tokmakov
Description : Processes market-data book updates on the BookBuilder thread.
============================================================================**/

#include "book_builder_module.hpp"
#include "logger_factory.hpp"
#include "error_code.hpp"

#include <expected>

namespace trading::order_book
{
    BookBuilderModule::BookBuilderModule(const config::Config& config,
                                         common::CVQueue<BookUpdate>& book_update_queue,
                                         common::CVQueue<MarketEvent>& strategy_event_queue,
                                         common::CVQueue<recording::RecordingEvent>& recording_queue) noexcept :
        bookConfig { config.orderBook },
        bookUpdateQueue { book_update_queue },
        orderBook { bookConfig.depthValue },
        marketEventDispatcher {
            strategy_event_queue,recording_queue
        },
        bookBuilder {
            config.instrument, orderBook, marketEventDispatcher
        },
        /* snapshotProvider {
            exchangeFactory.createSnapshotProvider(config)
        },*/
        logger {
            logging::LoggerFactory::getLogger()
        }
    {
    }

    void BookBuilderModule::run()
    {
#if 0
        // FIXME: Symbol --> member of BookBuilderModule
        const std::expected<Snapshot, common::ErrorCode> snapshot = snapshotProvider->getSnapshot("BTCUSDT", bookConfig.depthValue );
        if (!snapshot.has_value()) {
            logger->error("Failed to get snapshot");
            metrics.increment<metrics::MetricType::MarketDataSnapshotsFetchFailed>();
            return;
        }

        metrics.increment<metrics::MetricType::MarketDataSnapshots>();

        if (BookBuilder::UpdateResult::Applied != bookBuilder.applySnapshot(snapshot.value())) {
            logger->error("Failed to apply book builder snapshot");
            metrics.increment<metrics::MetricType::MarketDataSnapshotApplyFailed>();
            return;
        }
#endif

        BookUpdate bookUpdate;
        while (bookUpdateQueue.waitPop(bookUpdate))
        {
            const auto _ = bookBuilder.onBookUpdate(bookUpdate);
            bookUpdate.clear();
        }
    }
}
