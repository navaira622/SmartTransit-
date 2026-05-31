#pragma once
#include "exceptions/VehicleException.h"

class VehicleOverCapacityException : public VehicleException {
public:
    VehicleOverCapacityException();

    CustomString getCategory() const override;
};