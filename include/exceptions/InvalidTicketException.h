#pragma once
#include "exceptions/TicketException.h"

class InvalidTicketException : public TicketException {
public:
    InvalidTicketException(const CustomString& msg,
                           const CustomString& src = "TicketController",
                           int code = 6001);

    CustomString getCategory() const override;
};