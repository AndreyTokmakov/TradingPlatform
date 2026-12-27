/**============================================================================
Name        : risk_manager.hpp
Created on  : 18.08.2026
Author      : Andrei Tokmakov
Description : risk_manager.hpp
============================================================================**/

#pragma once

#include "order.hpp"
#include "position.hpp"
#include "../src/risk/risk.hpp"
#include "risk_limits.hpp"

namespace trading::risk
{
    class RiskManager final
    {
    public:
        RiskManager() noexcept;
        explicit RiskManager(const RiskLimits& risk_limits) noexcept;

        void setLimits(const RiskLimits& risk_limits) noexcept;

        [[nodiscard]]
        RiskResult checkOrder(const order_management::OrderRequest& request,
                              const position::Position& position);

        [[nodiscard]]
        RiskReason lastReason() const noexcept;

    private:
        RiskLimits limits {};
        RiskReason reason { RiskReason::None };
    };
}
