#include "exceptions/TicketAlreadyUsedException.h"

TicketAlreadyUsedException::TicketAlreadyUsedException(
    const CustomString& msg,
    const CustomString& src,
    int code)
    : TicketException(msg, src, code) {}

CustomString TicketAlreadyUsedException::getCategory() const {
    return "TicketAlreadyUsedException";
}