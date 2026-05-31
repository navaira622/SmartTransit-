#include "exceptions/VehicleException.h"

VehicleException::VehicleException(const CustomString& msg,
                                   const CustomString& src,
                                   int code)
    : TransitException(msg, src, code)
{
}

CustomString VehicleException::getCategory() const {
    return "VehicleException";
}