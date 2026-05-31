#pragma once
#include "exceptions/ValidationException.h"

class InvalidDateException : public ValidationException {
public:
    InvalidDateException(const CustomString& msg,
                         const CustomString& src = "CustomDate",
                         int code = 1001);

    CustomString getCategory() const override;
};