#pragma once
#include "exceptions/TripException.h"

class NoDriverAssignedException : public TripException {
public:
    NoDriverAssignedException();

    CustomString getCategory() const override;
};