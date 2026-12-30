

#include <iostream>

#include "error_code.hpp"
#include "Execution/execution_command.hpp"
#include "Execution/execution_event.hpp"
#include "MarketData/market_event.hpp"
#include "Strategy/strategy_event.hpp"
#include "config.hpp"
#include "modules/OMS/include/order_management_system.hpp"


namespace
{
    [[maybe_unused]]
    [[nodiscard]]
    trading::order_management::OmsSettings makeOmsSettings(const trading::config::OmsConfig& config)
    {
        return {
            .strategyBatchSize = config.strategyBatchSize,
            .executionBatchSize = config.executionBatchSize,
            .riskLimits = {
                .maxOrderQuantity = config.risk.maxOrderQuantity,
                .maxPositionQuantity = config.risk.maxPositionQuantity,
                .maxNotional = config.risk.maxNotional
            }
        };
    }
}




// TODO:
//  - OMS: gateway_event.hpp  должен оставить в OMS ???
//  - OMS Tests:  где оставить test_order_management_system.hpp
//  - OMS Tests:  test_support нужно перести куда то ??



// TODO:
//  - Raname OrderManagementSystem -> OrderManagementModule

int main([[maybe_unused]] const int argc,
        [[maybe_unused]] char** argv)
{

    [[maybe_unused]]
    trading::common::ErrorCode error_code = trading::common::ErrorCode::InvalidArgument;

    [[maybe_unused]]
    trading::execution::CancelOrderCommand cancel_order_command;

    [[maybe_unused]]
    trading::market_data::MarketEvent market_event;


    return EXIT_SUCCESS;
}





