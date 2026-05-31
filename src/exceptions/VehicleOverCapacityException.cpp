#include "exceptions/VehicleOverCapacityException.h"

VehicleOverCapacityException::VehicleOverCapacityException()
    : VehicleException("Vehicle exceeded capacity", "Vehicle", 201) {}

CustomString VehicleOverCapacityException::getCategory() const {
    return "VehicleOverCapacityException";
}