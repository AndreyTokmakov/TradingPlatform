/**============================================================================
Name        : book_level_update.hpp
Created on  : 28.09.2026
Author      : Andrei Tokmakov
Description : book_level_update.hpp
============================================================================**/

#pragma once

#include "types.hpp"
#include "price.hpp"
#include "quantity.hpp"

namespace trading::market_data
{
    struct PriceLevelUpdate
    {
        Side side { Side::Buy };
        Price price {};
        Quantity quantity {};
    };
}

