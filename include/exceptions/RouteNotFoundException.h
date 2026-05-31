#pragma once
#include "exceptions/RouteException.h"

class RouteNotFoundException : public RouteException {
public:
    RouteNotFoundException();

    CustomString getCategory() const override;
};