#include "exceptions/PaymentException.h"

PaymentException::PaymentException(const CustomString& msg,
                                   const CustomString& src,
                                   int code)
    : TransitException(msg, src, code) {}

CustomString PaymentException::getCategory() const {
    return "PaymentException";
}