#include "exceptions/EmptyStringException.h"

EmptyStringException::EmptyStringException(
    const CustomString& msg,
    const CustomString& src,
    int code)
    : ValidationException(msg, src, code)
{}