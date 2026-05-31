#pragma once
#include "exceptions/TransitException.h"

class RouteException : public TransitException {
public:
    RouteException(const CustomString& msg,
                   const CustomString& src = "RouteController",
                   int code = 300);

    CustomString getCategory() const override;
};