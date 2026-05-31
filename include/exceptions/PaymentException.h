#pragma once
#include "exceptions/TransitException.h"

class PaymentException : public TransitException {
public:
    PaymentException(const CustomString& msg,
                     const CustomString& src,
                     int code);

    CustomString getCategory() const override;
};