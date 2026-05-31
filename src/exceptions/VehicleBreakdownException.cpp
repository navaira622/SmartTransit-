#include "exceptions/VehicleBreakdownException.h"

VehicleBreakdownException::VehicleBreakdownException()
    : VehicleException("Vehicle breakdown detected", "Vehicle", 202) {}

CustomString VehicleBreakdownException::getCategory() const {
    return "VehicleBreakdownException";
}