#pragma once

#include "entities/IPaymentProcessor.h"

class TransitCardProcessor : public IPaymentProcessor {
public:
    TransitCardProcessor();

    bool processPayment(double amount) override;
    bool refund(const CustomString& transactionId) override;
    CustomString getPaymentMethod() const override;
    CustomString generateTransactionId() const override;
    bool validateDetails() const override;
};