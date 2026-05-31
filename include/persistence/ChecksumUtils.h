#pragma once
#include <string>

class ChecksumUtils {
public:
    static unsigned long generate(const std::string& data) {
        unsigned long hash = 5381;

        for (char c : data) {
            hash = ((hash << 5) + hash) + c;
        }

        return hash;
    }
};