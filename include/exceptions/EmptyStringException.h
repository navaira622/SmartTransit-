#pragma once
#include "exceptions/ValidationException.h"

class EmptyStringException : public ValidationException
{
public:
    EmptyStringException(const CustomString& msg,
                         const CustomString& src,
                         int code);
};