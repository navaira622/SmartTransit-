#pragma once
#include <fstream>
#include "utilities/CustomString.h"

namespace BinaryIO {

// Write primitive
template<typename T>
void write(std::ofstream& out, const T& value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

// Read primitive
template<typename T>
void read(std::ifstream& in, T& value) {
    in.read(reinterpret_cast<char*>(&value), sizeof(T));
}

// Write CustomString
void writeString(std::ofstream& out, const CustomString& str);

// Read CustomString
CustomString readString(std::ifstream& in);

}