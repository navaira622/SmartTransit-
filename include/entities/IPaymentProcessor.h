#pragma once

#include "utilities/CustomString.h"

class IPaymentProcessor {
public:
    virtual ~IPaymentProcessor() = default;

    // Core payment operations
    virtual bool processPayment(double amount) = 0;
    virtual bool refund(const CustomString& transactionId) = 0;

    virtual CustomString getPaymentMethod() const = 0;

    virtual CustomString generateTransactionId() const = 0;

    virtual bool validateDetails() const = 0;
};