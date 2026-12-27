/**============================================================================
Name        : risk_limits.hpp
Created on  : 18.08.2026
Author      : Andrei Tokmakov
Description : risk_limits.hpp
============================================================================**/

#pragma once

#include "price.hpp"
#include "quantity.hpp"

namespace trading::risk
{
    struct RiskLimits
    {
        Quantity maxOrderQuantity {};
        Quantity maxPositionQuantity {};
        Price maxNotional {};
    };
}
