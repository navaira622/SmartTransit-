#include "exceptions/InsufficientFundsException.h"

InsufficientFundsException::InsufficientFundsException(const CustomString& msg,
                                                       const CustomString& src,
                                                       int code)
    : PaymentException(msg, src, code) {}

CustomString InsufficientFundsException::getCategory() const {
    return "InsufficientFundsException";
}