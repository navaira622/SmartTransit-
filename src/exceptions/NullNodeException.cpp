#include "exceptions/NullNodeException.h"

NullNodeException::NullNodeException(const CustomString& msg,
                                     const CustomString& src,
                                     int code)
    : ContainerException(msg, src, code) {}

CustomString NullNodeException::getCategory() const {
    return "NullNodeException";
}