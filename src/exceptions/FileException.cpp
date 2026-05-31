#include "exceptions/FileException.h"

FileException::FileException(const CustomString& msg,
                             const CustomString& src,
                             int code)
    : TransitException(msg, src, code)
{
}

CustomString FileException::getCategory() const {
    return "FileException";
}