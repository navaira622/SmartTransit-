#pragma once
#include "exceptions/PaymentException.h"

class PaymentDeclinedException : public PaymentException {
public:
    PaymentDeclinedException(const CustomString& msg,
                             const CustomString& src = "PaymentController",
                             int code = 400);

    CustomString getCategory() const override;
};