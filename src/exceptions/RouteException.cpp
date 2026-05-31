#include "exceptions/RouteException.h"

RouteException::RouteException(const CustomString& msg,
                               const CustomString& src,
                               int code)
    : TransitException(msg, src, code) {}

CustomString RouteException::getCategory() const {
    return "RouteException";
}