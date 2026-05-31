#include "exceptions/ValidationException.h"

ValidationException::ValidationException(const CustomString& msg,
                                         const CustomString& src,
                                         int code)
    : TransitException(msg, src, code)
{
}

CustomString ValidationException::getCategory() const {
    return "ValidationException";
}