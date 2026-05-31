#pragma once
#include "exceptions/ValidationException.h"

class InvalidTimeException : public ValidationException {
public:
    InvalidTimeException(const CustomString& msg,
                         const CustomString& src = "CustomTime",
                         int code = 1002);

    CustomString getCategory() const override;
};