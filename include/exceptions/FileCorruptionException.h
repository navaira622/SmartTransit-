#pragma once
#include "exceptions/FileException.h"

class FileCorruptionException : public FileException {
public:
    FileCorruptionException(const CustomString& msg,
                            const CustomString& src = "FileController",
                            int code = 500);

    CustomString getCategory() const override;
};