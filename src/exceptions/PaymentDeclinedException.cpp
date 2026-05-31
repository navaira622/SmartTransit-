#include "exceptions/PaymentDeclinedException.h"

PaymentDeclinedException::PaymentDeclinedException(const CustomString& msg,
                                                   const CustomString& src,
                                                   int code)
    : PaymentException(msg, src, code) {}

CustomString PaymentDeclinedException::getCategory() const {
    return "PaymentDeclinedException";
}