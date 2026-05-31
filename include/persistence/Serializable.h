#pragma once
#include <fstream>

class Serializable {
public:
    virtual ~Serializable() = default;

    virtual void serialize(std::ofstream& out) const = 0;
    virtual void deserialize(std::ifstream& in) = 0;
};