#pragma once
#include "exceptions/VehicleException.h"

class VehicleBreakdownException : public VehicleException {
public:
    VehicleBreakdownException();

    CustomString getCategory() const override;
};