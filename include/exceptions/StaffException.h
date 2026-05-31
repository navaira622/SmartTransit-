#pragma once
#include "exceptions/TransitException.h"

class StaffException : public TransitException {
public:
    StaffException(const CustomString& msg,
                   const CustomString& src,
                   int code);

    CustomString getCategory() const override;
};