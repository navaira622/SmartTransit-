#pragma once
#include "exceptions/TripException.h"

class TripCancelledException : public TripException {
public:
    TripCancelledException();

    CustomString getCategory() const override;
};