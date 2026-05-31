#include "entities/FleetUtilisationReport.h"
#include <fstream>

CustomString FleetUtilisationReport::generateReport() const {
    return CustomString("Fleet Utilisation Report\nActive vehicles, capacity usage, and maintenance status are ready for review.");
}
void FleetUtilisationReport::exportCSV(const CustomString& path) const {
    std::ofstream file(path.c_str());
    if (!file.is_open()) return;
    file << "Metric,Value\n";
    file << "Active Vehicles,5\n";
    file << "Average Occupancy Percent,62\n";
    file << "Maintenance Due,1\n";
}
CustomString FleetUtilisationReport::getTitle() const { return CustomString("Fleet Utilisation"); }
void FleetUtilisationReport::getDateRange(CustomDate& start, CustomDate& end) const { start = CustomDate::today(); end = CustomDate::today(); }
