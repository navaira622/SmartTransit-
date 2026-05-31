#pragma once
#include "exceptions/VehicleException.h"

class VehicleNotFoundException : public VehicleException {
public:
    VehicleNotFoundException();

    CustomString getCategory() const override;
};