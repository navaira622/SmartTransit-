#include "exceptions/StaffException.h"

StaffException::StaffException(const CustomString& msg,
                               const CustomString& src,
                               int code)
    : TransitException(msg, src, code) {}

CustomString StaffException::getCategory() const {
    return "StaffException";
}