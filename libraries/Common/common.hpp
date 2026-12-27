/**============================================================================
Name        : common.hpp
Created on  : 09.10.2026
Author      : Andrei Tokmakov
Description : common.hpp
============================================================================**/

#pragma once

#include "condition_variable_queue.hpp"
#include "worker.hpp"

namespace trading::common
{
    template <typename Ty>
    using Queue = concurrency::Queue<Ty>;

    template <typename Ty>
    using CVQueue = concurrency::ConditionVariableQueue<Ty>;
}
