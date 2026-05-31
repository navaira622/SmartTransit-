#pragma once

#include "exceptions/TicketException.h"

class TicketAlreadyUsedException : public TicketException {
public:
    TicketAlreadyUsedException(const CustomString& msg,
                               const CustomString& src = "TicketController",
                               int code = 400);

    CustomString getCategory() const override;
};