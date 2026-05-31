#pragma once
#include "exceptions/StaffException.h"

class UnauthorisedAccessException : public StaffException {
public:
    UnauthorisedAccessException(const CustomString& msg,
                                const CustomString& src = "AuthController",
                                int code = 403);

    CustomString getCategory() const override;
};