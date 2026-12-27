#include "tests.hpp"

#include <iostream>
#include <vector>
#include <string_view>


namespace
{
    using namespace oms;

    void runTests()
    {
#if 0
        order_validation::testInvalidInstrument();
        order_validation::testInvalidQuantity();
        order_validation::testInvalidLimitPrice();
        order_validation::testNegativeQuantity();
        order_validation::testNegativeLimitPrice();
        order_validation::testValidMarketOrder();
        order_validation::testInvalidOrderType();
        order_validation::testInvalidTimeInForce();
        order_validation::testOrderIdNotConsumedOnValidationFailure();
#endif

#if 0
        order_creation::testValidOrderCreation();
        order_creation::testOrderIdIncrement();
        order_creation::testMultipleOrdersCreation();
        order_creation::testOrderCreationEventPublished();
        order_creation::testCreateOrderCommandPublished();
        order_creation::testCreatedOrderHasZeroFilledQuantity();
        order_creation::testCreatedOrderHasNoExchangeOrderId();
        order_creation::testCreatedOrderIsOpen();
        order_creation::testOrderCreationDoesNotModifyPosition();
#endif

#if 0
        risk_management::testMaxOrderQuantityExceeded();
        risk_management::testMaxOrderQuantityAccepted();
        risk_management::testMaxPositionQuantityExceeded();
        risk_management::testMaxPositionQuantityAccepted();
        risk_management::testMaxNotionalExceeded();
        risk_management::testMaxNotionalAccepted();
        risk_management::testRiskLimitsFromConfig();
        risk_management::testRiskRejectionEventPublished();
        risk_management::testRiskRejectionDoesNotCreateOrder();
        risk_management::testRiskRejectionDoesNotPublishExecutionCommand();
        risk_management::testOrderIdNotConsumedOnRiskRejection();
#endif

#if 0
        order_submission::testOrderSubmissionSuccess();
        order_submission::testOrderSubmissionRejected();
        order_submission::testOrderSubmissionExchangeOrderId();
        order_submission::testOrderSubmissionEventPublished();
        order_submission::testSubmissionErrorHandling();
        order_submission::testUnknownOrderSubmission();
        order_submission::testDuplicateSubmissionResult();
        order_submission::testSubmissionClientOrderIdMismatch();
        order_submission::testDuplicateSubmissionConflictingExchangeOrderId();
        order_submission::testSubmissionResultDoesNotModifyOtherOrders();
#endif

#if 1
        execution_reports::testExecutionReportNew();
        execution_reports::testPartialFill();
        execution_reports::testFullFill();
        execution_reports::testMultiplePartialFills();
        execution_reports::testPartialFillThenFullFill();
        execution_reports::testExecutionReportUnknownOrder();
        execution_reports::testDuplicateExecutionReport();
        /// execution_reports::testOutOfOrderExecutionReports();
        /// execution_reports::testTradeCorrection();
        /// execution_reports::testTradeCancel();
        execution_reports::testExecutionReportSetsExchangeOrderId();
        execution_reports::testExecutionReportStatusConsistency();
#endif

#if 0
        order_lifecycle::testCancelFilledOrder();
        order_lifecycle::testCancelPartiallyFilledOrder();
        order_lifecycle::testCancelStrategyOwnership();
        order_lifecycle::testCancelUnknownOrder();
        order_lifecycle::testCancelAlreadyCanceledOrder();
        order_lifecycle::testCancelPendingNewOrder();
        order_lifecycle::testPendingNewToNew();
        order_lifecycle::testPendingNewToRejected();
        order_lifecycle::testNewToPartiallyFilled();
        order_lifecycle::testPartiallyFilledToFilled();
        order_lifecycle::testNewToPendingCancel();
        order_lifecycle::testPendingCancelToCanceled();
        order_lifecycle::testPendingCancelToNew();
        order_lifecycle::testNewToPendingReplace();
        order_lifecycle::testPendingReplaceToNew();
        order_lifecycle::testPendingReplaceRejected();
        order_lifecycle::testTerminalStateImmutability();
        order_lifecycle::testLateExecutionReportAfterCancel();
#endif

#if 0
        order_modification::TestReplaceOrderPrice();
        order_modification::TestReplaceOrderQuantity();
        order_modification::TestReplaceOrderPriceAndQuantity();
        order_modification::TestReplacePartiallyFilledOrder();
        order_modification::TestReplaceOrderRejected();
        order_modification::TestReplacePartiallyFilledOrderRejected();
        order_modification::TestReplaceOrderMultipleTimes();
        order_modification::TestReplaceUnknownOrder();
        order_modification::TestReplaceOrderWithoutChanges();
        order_modification::TestReplacePendingNewOrder();
        order_modification::TestReplacePendingCancelOrder();
        order_modification::TestReplaceCanceledOrder();
        order_modification::TestReplaceFilledOrder();
        order_modification::TestReplaceOrderStrategyOwnership();
        order_modification::TestReplaceOrderWithInvalidPrice();
        order_modification::TestReplaceOrderWithInvalidQuantity();
        order_modification::TestReplaceQuantityBelowFilledQuantity();
        order_modification::TestReplaceResponseWithMismatchedOrderId();
#endif
    }
}



int main([[maybe_unused]] const int argc,
        [[maybe_unused]] char** argv)
{
    runTests();

    return EXIT_SUCCESS;
}