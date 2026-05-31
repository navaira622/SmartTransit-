#pragma once
#include "exceptions/StaffException.h"

class LicenseExpiredException : public StaffException {
public:
    LicenseExpiredException(const CustomString& msg,
                            const CustomString& src = "StaffController",
                            int code = 410);

    CustomString getCategory() const override;
};