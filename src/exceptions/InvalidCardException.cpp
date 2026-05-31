#include "exceptions/InvalidCardException.h"

InvalidCardException::InvalidCardException(const CustomString& msg,
                                           const CustomString& src,
                                           int code)
    : PaymentException(msg, src, code) {}

CustomString InvalidCardException::getCategory() const {
    return "InvalidCardException";
}