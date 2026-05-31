#include "exceptions/NoDriverAssignedException.h"

NoDriverAssignedException::NoDriverAssignedException()
    : TripException("No driver assigned to trip", "TripController", 403) {}

CustomString NoDriverAssignedException::getCategory() const {
    return "NoDriverAssignedException";
}