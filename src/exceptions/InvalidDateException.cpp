#include "exceptions/InvalidDateException.h"

InvalidDateException::InvalidDateException(const CustomString& msg,
                                           const CustomString& src,
                                           int code)
    : ValidationException(msg, src, code) {}

CustomString InvalidDateException::getCategory() const {
    return "InvalidDateException";
}