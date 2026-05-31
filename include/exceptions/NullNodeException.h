#pragma once
#include "exceptions/ContainerException.h"

class NullNodeException : public ContainerException {
public:
    NullNodeException(const CustomString& msg,
                      const CustomString& src = "LinkedList",
                      int code = 2002);

    CustomString getCategory() const override;
};