#include "entities/CashProcessor.h"
#include <cstdlib>
#include <ctime>

CashProcessor::CashProcessor()
    : m_receivedAmount(0.0), m_changeReturned(0.0) {}

bool CashProcessor::processPayment(double amount) {
    if (amount <= 0)
        return false;

    m_receivedAmount = amount;
    m_changeReturned = 0.0;
    return true;
}

bool CashProcessor::refund(const CustomString& transactionId) {
    (void)transactionId;
    return true;
}

CustomString CashProcessor::getPaymentMethod() const {
    return "Cash";
}

CustomString CashProcessor::generateTransactionId() const {
    std::srand((unsigned)std::time(nullptr));
    int id = std::rand() % 1000000;

    return CustomString("CASH_TXN_") +
           CustomString(std::to_string(id).c_str());
}

bool CashProcessor::validateDetails() const {
    return true;
}