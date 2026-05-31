#include "entities/RouteEfficiencyReport.h"
#include <fstream>

RouteEfficiencyReport::RouteEfficiencyReport(const CustomDate& start, const CustomDate& end)
    : m_startDate(start), m_endDate(end) {}

void RouteEfficiencyReport::addRoute(Route* route) {
    if (route) {
        m_routes.append(route);
    }
}

CustomString RouteEfficiencyReport::generateReport() const {
    double totalEfficiency = 0.0;
    int count = m_routes.size();

    for (int i = 0; i < count; i++) {
        Route* r = m_routes[i];

        int stops = r->getTotalStops();
        double distance = r->getTotalDistanceKm();

        // efficiency = stops per km (simple metric)
        if (distance > 0)
            totalEfficiency += (stops / distance);
    }

    double avg = (count > 0) ? (totalEfficiency / count) : 0.0;

    CustomString result = "Route Efficiency Score: ";
    result += CustomString(std::to_string(avg).c_str());

    return result;
}

void RouteEfficiencyReport::exportCSV(const CustomString& path) const {
    std::ofstream file(path.c_str());

    file << "RouteID,Stops,DistanceKm,Efficiency\n";

    for (int i = 0; i < m_routes.size(); i++) {
        Route* r = m_routes[i];

        double distance = r->getTotalDistanceKm();
        int stops = r->getTotalStops();

        double efficiency = (distance > 0) ? (stops / distance) : 0;

        file << r->getRouteId() << ","
             << stops << ","
             << distance << ","
             << efficiency
             << "\n";
    }

    file.close();
}

CustomString RouteEfficiencyReport::getTitle() const {
    return "Route Efficiency Report";
}

void RouteEfficiencyReport::getDateRange(CustomDate& start, CustomDate& end) const {
    start = m_startDate;
    end = m_endDate;
}