#pragma once
#include "exceptions/PaymentException.h"

class InsufficientFundsException : public PaymentException {
public:
    InsufficientFundsException(const CustomString& msg,
                               const CustomString& src = "PaymentController",
                               int code = 402);

    CustomString getCategory() const override;
};