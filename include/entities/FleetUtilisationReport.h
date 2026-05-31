#pragma once
#include "IReportGenerator.h"

class FleetUtilisationReport : public IReportGenerator {
public:
    CustomString generateReport() const override;
    void exportCSV(const CustomString& path) const override;
    CustomString getTitle() const override;
    void getDateRange(CustomDate& start, CustomDate& end) const override;
};