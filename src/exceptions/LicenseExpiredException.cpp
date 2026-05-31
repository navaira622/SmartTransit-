#include "exceptions/LicenseExpiredException.h"

LicenseExpiredException::LicenseExpiredException(const CustomString& msg,
                                                 const CustomString& src,
                                                 int code)
    : StaffException(msg, src, code) {}

CustomString LicenseExpiredException::getCategory() const {
    return "LicenseExpiredException";
}