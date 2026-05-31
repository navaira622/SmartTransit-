#pragma once
#include "exceptions/ContainerException.h"

class IndexOutOfBoundsException : public ContainerException {
public:
    IndexOutOfBoundsException(const CustomString& msg,
                              const CustomString& src = "DynamicArray",
                              int code = 2001);

    CustomString getCategory() const override;
};