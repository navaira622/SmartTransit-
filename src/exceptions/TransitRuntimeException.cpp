#include "exceptions/TransitRuntimeException.h"

TransitRuntimeException::TransitRuntimeException(
    const CustomString& msg,
    const CustomString& src,
    int code)
    : TransitException(msg, src, code)
{
}

CustomString TransitRuntimeException::getCategory() const
{
    return "Runtime";
}