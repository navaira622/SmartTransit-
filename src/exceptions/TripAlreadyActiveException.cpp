#include "exceptions/TripAlreadyActiveException.h"

TripAlreadyActiveException::TripAlreadyActiveException()
    : TripException("Trip already active", "TripController", 401) {}

CustomString TripAlreadyActiveException::getCategory() const {
    return "TripAlreadyActiveException";
}