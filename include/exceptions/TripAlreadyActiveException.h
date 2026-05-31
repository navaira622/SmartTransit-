#pragma once
#include "exceptions/TripException.h"

class TripAlreadyActiveException : public TripException {
public:
    TripAlreadyActiveException();

    CustomString getCategory() const override;
};