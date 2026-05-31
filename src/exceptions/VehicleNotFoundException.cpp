#include "exceptions/VehicleNotFoundException.h"

VehicleNotFoundException::VehicleNotFoundException()
    : VehicleException("Vehicle not found", "FleetController", 404) {}

CustomString VehicleNotFoundException::getCategory() const {
    return "VehicleNotFoundException";
}