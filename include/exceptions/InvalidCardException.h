#pragma once
#include "exceptions/PaymentException.h"

class InvalidCardException : public PaymentException {
public:
    InvalidCardException(const CustomString& msg,
                         const CustomString& src = "PaymentController",
                         int code = 403);

    CustomString getCategory() const override;
};