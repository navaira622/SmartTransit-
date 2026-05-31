#pragma once
#include "exceptions/StaffException.h"

class DriverNotFoundException : public StaffException {
public:
    DriverNotFoundException(const CustomString& msg,
                            const CustomString& src = "StaffController",
                            int code = 404);

    CustomString getCategory() const override;
};