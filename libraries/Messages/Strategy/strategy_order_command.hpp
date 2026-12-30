/**============================================================================
Name        : strategy_order_command.hpp
Created on  : 30.12.2026
Author      : Andrei Tokmakov
Description : Strategy Order Command
============================================================================**/

#pragma once

#include "Oms/order.hpp"
#include <variant>

namespace trading::order_management
{
    using StrategyOrderCommand = std::variant<
      OrderRequest,
      OrderCancelRequest,
      OrderReplaceRequest,
      OrderCancelAllRequest,
      OrderMassReplaceRequest
  >;
}
