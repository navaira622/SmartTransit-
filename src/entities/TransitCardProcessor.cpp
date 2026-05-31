#include "entities/TransitCardProcessor.h"

TransitCardProcessor::TransitCardProcessor() {}

bool TransitCardProcessor::processPayment(double amount) {
    if (amount <= 0)
        return false;

    return true;
}

bool TransitCardProcessor::refund(const CustomString& transactionId) {
    (void)transactionId;
    return true;
}

CustomString TransitCardProcessor::getPaymentMethod() const {
    return "TransitCard";
}

CustomString TransitCardProcessor::generateTransactionId() const {
    return "CARD_TXN_001";
}

bool TransitCardProcessor::validateDetails() const {
    return true;
}
