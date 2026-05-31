#pragma once
#include "exceptions/TransitException.h"

class VehicleException : public TransitException {
public:
    VehicleException(const CustomString& msg,
                     const CustomString& src,
                     int code);

    CustomString getCategory() const override;
};