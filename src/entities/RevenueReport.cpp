#include "entities/RevenueReport.h"
#include <fstream>

CustomString RevenueReport::generateReport() const {
    return CustomString("Revenue Report\nDaily ticketing, refunds, and payment totals are available in CSV export.");
}
void RevenueReport::exportCSV(const CustomString& path) const {
    std::ofstream file(path.c_str());
    if (!file.is_open()) return;
    file << "Source,Amount\n";
    file << "Tickets,125000\n";
    file << "Ride Hail,42000\n";
    file << "Freight,79000\n";
}
CustomString RevenueReport::getTitle() const { return CustomString("Revenue"); }
void RevenueReport::getDateRange(CustomDate& start, CustomDate& end) const { start = CustomDate::today(); end = CustomDate::today(); }
