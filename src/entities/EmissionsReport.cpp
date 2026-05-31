#include "entities/EmissionsReport.h"
#include <fstream>

CustomString EmissionsReport::generateReport() const {
    return CustomString("Emissions Report\nElectric metro and scooter classes return zero direct emissions; diesel freight/bus emissions scale by kilometres.");
}
void EmissionsReport::exportCSV(const CustomString& path) const {
    std::ofstream file(path.c_str());
    if (!file.is_open()) return;
    file << "VehicleType,CO2KgEstimate\n";
    file << "CityBus,90\n";
    file << "MetroTrain,0\n";
    file << "FreightTruck,350\n";
}
CustomString EmissionsReport::getTitle() const { return CustomString("Emissions Report"); }
void EmissionsReport::getDateRange(CustomDate& start, CustomDate& end) const { start = CustomDate::today(); end = CustomDate::today(); }
