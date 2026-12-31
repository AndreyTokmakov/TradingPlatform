/**============================================================================
Name        : recording_event.hpp
Created on  : 19.08.2026
Author      : Andrei Tokmakov
Description : Event passed to the recording module.
============================================================================**/

#pragma once

#include "Execution/execution_report.hpp"
#include "Oms/order.hpp"
#include "MarketData//market_event.hpp"

#include <variant>

namespace trading::recording
{
    using RecordingEvent = std::variant<
        market_data::MarketEvent,
        order_management::OrderRequest,
        execution::ExecutionReport
    >;
}
