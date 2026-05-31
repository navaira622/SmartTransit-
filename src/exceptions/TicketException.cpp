#include "exceptions/TicketException.h"

TicketException::TicketException(const CustomString& msg,
                                 const CustomString& src,
                                 int code)
    : TransitException(msg, src, code) {}

CustomString TicketException::getCategory() const {
    return "TicketException";
}