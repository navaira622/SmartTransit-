#include "exceptions/TripException.h"

TripException::TripException(const CustomString& msg,
                             const CustomString& src,
                             int code)
    : TransitException(msg, src, code) {}

CustomString TripException::getCategory() const {
    return "TripException";
}