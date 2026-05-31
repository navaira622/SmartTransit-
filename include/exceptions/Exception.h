#pragma once

#include "utilities/CustomString.h"

class Exception {
protected:
    CustomString message;
    CustomString source;
    int code;

public:
    Exception() : message(""), source(""), code(0) {}

    Exception(const CustomString& msg,
              const CustomString& src,
              int c)
        : message(msg), source(src), code(c) {}

    virtual CustomString getCategory() const = 0;

    CustomString getMessage() const { return message; }
    CustomString getSource() const { return source; }
    int getCode() const { return code; }

    virtual ~Exception() = default;
};