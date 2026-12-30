/**============================================================================
Name        : signal.hpp
Created on  : 21.08.2026
Author      : Andrei Tokmakov
Description : Trading strategy signal definition.
============================================================================**/

#pragma once

#include <cstdint>

namespace trading::strategy
{
    enum class Signal: uint8_t
    {
        None,
        Buy,
        Sell
    };
}
