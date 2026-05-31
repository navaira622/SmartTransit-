#pragma once
#include "exceptions/RouteException.h"

class RouteConflictException : public RouteException {
public:
    RouteConflictException();

    CustomString getCategory() const override;
};