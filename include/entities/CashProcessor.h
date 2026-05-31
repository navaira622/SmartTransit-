#pragma once

#include "entities/IPaymentProcessor.h"

class CashProcessor : public IPaymentProcessor {
private:
    double m_receivedAmount;
    double m_changeReturned;

public:
    CashProcessor();

    bool processPayment(double amount) override;
    bool refund(const CustomString& transactionId) override;

    CustomString getPaymentMethod() const override;
    CustomString generateTransactionId() const override;
    bool validateDetails() const override;
};