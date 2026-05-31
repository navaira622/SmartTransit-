#include "exceptions/InvalidCoordinateException.h"

InvalidCoordinateException::InvalidCoordinateException(const CustomString& msg,
                                                       const CustomString& src,
                                                       int code)
    : ValidationException(msg, src, code) {}

CustomString InvalidCoordinateException::getCategory() const {
    return "InvalidCoordinateException";
}