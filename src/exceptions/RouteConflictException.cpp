#include "exceptions/RouteConflictException.h"

RouteConflictException::RouteConflictException()
    : RouteException("Route conflict detected", "RouteController", 303) {}

CustomString RouteConflictException::getCategory() const {
    return "RouteConflictException";
}