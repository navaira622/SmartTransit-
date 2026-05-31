#include "entities/DriverPerformanceReport.h"
#include "entities/Driver.h"
#include <fstream>
#include <string>

DriverPerformanceReport::DriverPerformanceReport(const CustomDate& start, const CustomDate& end)
    : m_startDate(start), m_endDate(end) {}

void DriverPerformanceReport::addDriver(Driver* driver) {
    if (driver) {
        m_drivers.append(driver);
    }
}

CustomString DriverPerformanceReport::generateReport() const {
    double totalScore = 0.0;
    int count = m_drivers.size();

    for (int i = 0; i < count; i++) {
        Driver* d = m_drivers[i];

        // Performance formula (based on your Driver getters)
        double score =
            d->getHoursThisWeek() * 0.5
            - d->getIncidentCount() * 2.0;

        totalScore += score;
    }

    double avg = (count > 0) ? (totalScore / count) : 0.0;

    CustomString result = "Driver Performance Score: ";

    std::string temp = std::to_string(avg);
    result += CustomString(temp.c_str());

    return result;
}

void DriverPerformanceReport::exportCSV(const CustomString& path) const {
    std::ofstream file(path.c_str());

    file << "DriverIndex,HoursThisWeek,IncidentCount,Score\n";

    for (int i = 0; i < m_drivers.size(); i++) {
        Driver* d = m_drivers[i];

        double score =
            d->getHoursThisWeek() * 0.5
            - d->getIncidentCount() * 2.0;

        file << i << ","
             << d->getHoursThisWeek() << ","
             << d->getIncidentCount() << ","
             << score
             << "\n";
    }

    file.close();
}

CustomString DriverPerformanceReport::getTitle() const {
    return "Driver Performance Report";
}

void DriverPerformanceReport::getDateRange(CustomDate& start, CustomDate& end) const {
    start = m_startDate;
    end = m_endDate;
}