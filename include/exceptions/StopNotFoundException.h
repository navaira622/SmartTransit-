#pragma once
#include "exceptions/RouteException.h"

class StopNotFoundException : public RouteException {
public:
    StopNotFoundException();

    CustomString getCategory() const override;
};