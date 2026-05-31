#pragma once
#include "exceptions/TransitException.h"

class TicketException : public TransitException {
public:
    TicketException(const CustomString& msg,
                    const CustomString& src,
                    int code);

    CustomString getCategory() const override;
};