#include "exceptions/UnauthorisedAccessException.h"

UnauthorisedAccessException::UnauthorisedAccessException(const CustomString& msg,
                                                         const CustomString& src,
                                                         int code)
    : StaffException(msg, src, code) {}

CustomString UnauthorisedAccessException::getCategory() const {
    return "UnauthorisedAccessException";
}