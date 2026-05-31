#pragma once

#include "exceptions/VehicleException.h"

class CargoCriticalException : public VehicleException {
public:
    CargoCriticalException(const CustomString& msg = "Cargo temperature critical",
                           const CustomString& src = "RefrigeratedTruck",
                           int code = 400);
};