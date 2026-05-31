#pragma once
#include "exceptions/TransitException.h"

class TripException : public TransitException {
public:
    TripException(const CustomString& msg,
                  const CustomString& src = "TripController",
                  int code = 400);

    CustomString getCategory() const override;
};