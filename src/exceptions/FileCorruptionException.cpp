#include "exceptions/FileCorruptionException.h"

FileCorruptionException::FileCorruptionException(
    const CustomString& msg,
    const CustomString& src,
    int code)
    : FileException(msg, src, code)
{
}

CustomString FileCorruptionException::getCategory() const {
    return "FileCorruptionException";
}