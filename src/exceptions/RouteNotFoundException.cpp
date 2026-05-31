#include "exceptions/RouteNotFoundException.h"

RouteNotFoundException::RouteNotFoundException()
    : RouteException("Route not found", "RouteController", 301) {}

CustomString RouteNotFoundException::getCategory() const {
    return "RouteNotFoundException";
}