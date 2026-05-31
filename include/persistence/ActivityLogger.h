#pragma once
#include <fstream>
#include <ctime>
#include "utilities/CustomString.h"

class ActivityLogger {
public:
    static void log(const CustomString& user,
                    const CustomString& action)
    {
        std::ofstream file("data/transit_log.txt", std::ios::app);

        time_t now = time(nullptr);

        file << "[" << ctime(&now) << "] "
             << user << " -> "
             << action << "\n";
    }
};