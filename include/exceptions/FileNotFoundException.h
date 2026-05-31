#pragma once

#include "exceptions/FileException.h"

class FileNotFoundException : public FileException {
public:
    FileNotFoundException(const CustomString& msg,
                          const CustomString& src = "FileController",
                          int code = 404);

    CustomString getCategory() const override;
};