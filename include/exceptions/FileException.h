#pragma once
#include "exceptions/TransitException.h"

class FileException : public TransitException {
public:
    FileException(const CustomString& msg,
                  const CustomString& src,
                  int code);

    CustomString getCategory() const override;
};