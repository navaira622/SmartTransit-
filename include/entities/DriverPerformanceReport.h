#pragma once

#include "entities/IReportGenerator.h"
#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"
#include "datastructs/LinkedList.h"
#include "entities/Driver.h"

class DriverPerformanceReport : public IReportGenerator {
private:
    CustomDate m_startDate;
    CustomDate m_endDate;

    LinkedList<Driver*> m_drivers;

public:
    DriverPerformanceReport(const CustomDate& start, const CustomDate& end);

    void addDriver(Driver* driver);

    CustomString generateReport() const override;

    void exportCSV(const CustomString& path) const override;

    CustomString getTitle() const override;

    void getDateRange(CustomDate& start, CustomDate& end) const override;
};