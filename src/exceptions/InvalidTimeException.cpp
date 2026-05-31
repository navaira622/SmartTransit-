#include "exceptions/InvalidTimeException.h"

InvalidTimeException::InvalidTimeException(const CustomString& msg,
                                           const CustomString& src,
                                           int code)
    : ValidationException(msg, src, code) {}

CustomString InvalidTimeException::getCategory() const {
    return "InvalidTimeException";
}