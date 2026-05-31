#include "exceptions/InvalidTicketException.h"

InvalidTicketException::InvalidTicketException(const CustomString& msg,
                                               const CustomString& src,
                                               int code)
    : TicketException(msg, src, code) {}

CustomString InvalidTicketException::getCategory() const {
    return "InvalidTicketException";
}