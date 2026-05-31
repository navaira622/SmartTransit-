#include "exceptions/IndexOutOfBoundsException.h"

IndexOutOfBoundsException::IndexOutOfBoundsException(const CustomString& msg,
                                                     const CustomString& src,
                                                     int code)
    : ContainerException(msg, src, code) {}

CustomString IndexOutOfBoundsException::getCategory() const {
    return "IndexOutOfBoundsException";
}