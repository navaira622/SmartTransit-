#include "utilities/BinaryIO.h"

namespace BinaryIO {

void writeString(std::ofstream& out, const CustomString& str) {
    int len = str.length();
    write(out, len);
    out.write(str.c_str(), len);
}

CustomString readString(std::ifstream& in) {
    int len;
    read(in, len);

    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';

    CustomString result(buffer);
    delete[] buffer;
    return result;
}

}