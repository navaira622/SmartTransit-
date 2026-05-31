#include "exceptions/FileNotFoundException.h"

FileNotFoundException::FileNotFoundException(
    const CustomString& msg,
    const CustomString& src,
    int code)
    : FileException(msg, src, code) {}

CustomString FileNotFoundException::getCategory() const {
    return "FileNotFoundException";
}