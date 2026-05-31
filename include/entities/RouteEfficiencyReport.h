#pragma once

#include "entities/IReportGenerator.h"
#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"
#include "datastructs/LinkedList.h"
#include "entities/Route.h"

class RouteEfficiencyReport : public IReportGenerator {
private:
    CustomDate m_startDate;
    CustomDate m_endDate;

    LinkedList<Route*> m_routes;

public:
    RouteEfficiencyReport(const CustomDate& start, const CustomDate& end);

    void addRoute(Route* route);

    CustomString generateReport() const override;

    void exportCSV(const CustomString& path) const override;

    CustomString getTitle() const override;

    void getDateRange(CustomDate& start, CustomDate& end) const override;
};