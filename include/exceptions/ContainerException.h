#pragma once
#include "exceptions/TransitException.h"

class ContainerException : public TransitException {
public:
    ContainerException(const CustomString& msg,
                       const CustomString& src,
                       int code);

    CustomString getCategory() const override;
};