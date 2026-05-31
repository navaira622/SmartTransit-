#include "exceptions/ContainerException.h"

ContainerException::ContainerException(const CustomString& msg,
                                       const CustomString& src,
                                       int code)
    : TransitException(msg, src, code) {}

CustomString ContainerException::getCategory() const {
    return "ContainerException";
}