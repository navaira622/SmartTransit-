#pragma once
#include "exceptions/ValidationException.h"

class InvalidCoordinateException : public ValidationException {
public:
    InvalidCoordinateException(const CustomString& msg,
                               const CustomString& src = "GeoCoordinate",
                               int code = 1003);

    CustomString getCategory() const override;
};