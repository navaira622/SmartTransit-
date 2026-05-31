#include "exceptions/StopNotFoundException.h"

StopNotFoundException::StopNotFoundException()
    : RouteException("Stop not found", "RouteController", 302) {}

CustomString StopNotFoundException::getCategory() const {
    return "StopNotFoundException";
}