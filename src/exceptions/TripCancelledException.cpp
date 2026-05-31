#include "exceptions/TripCancelledException.h"

TripCancelledException::TripCancelledException()
    : TripException("Trip cancelled", "TripController", 402) {}

CustomString TripCancelledException::getCategory() const {
    return "TripCancelledException";
}