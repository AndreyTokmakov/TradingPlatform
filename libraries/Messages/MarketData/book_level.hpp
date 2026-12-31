 /**============================================================================
Name        : book_level.hpp
Created on  : 15.08.2026
Author      : Andrei Tokmakov
Description : book_level.hpp
============================================================================**/

#pragma once

#include "price.hpp"
#include "quantity.hpp"

namespace trading::market_data
{
    struct BookLevel
    {
        Price price;
        Quantity quantity;
    };
}

