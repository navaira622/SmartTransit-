#include "exceptions/DriverNotFoundException.h"

DriverNotFoundException::DriverNotFoundException(const CustomString& msg,
                                                 const CustomString& src,
                                                 int code)
    : StaffException(msg, src, code) {}

CustomString DriverNotFoundException::getCategory() const {
    return "DriverNotFoundException";
}