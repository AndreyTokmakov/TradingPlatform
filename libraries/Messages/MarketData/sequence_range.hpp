/**============================================================================
Name        : sequence_range.hpp
Created on  : 28.09.2026
Author      : Andrei Tokmakov
Description : sequence_range.hpp
============================================================================**/

#pragma once

#include "types.hpp"

namespace trading::market_data
{
    struct SequenceRange
    {
        SequenceNumber first { 0 };
        SequenceNumber last { 0 };
    };
}
