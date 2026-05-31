#pragma once
#include "exceptions/TransitException.h"

class ValidationException : public TransitException {
public:
    ValidationException(const CustomString& msg,
                        const CustomString& src,
                        int code);

    CustomString getCategory() const override;
};