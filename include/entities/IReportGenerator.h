#pragma once

#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"

class IReportGenerator {
public:
    virtual ~IReportGenerator() = default;

    virtual CustomString generateReport() const = 0;

    virtual void exportCSV(const CustomString& path) const = 0;

    virtual CustomString getTitle() const = 0;

    virtual void getDateRange(CustomDate& start, CustomDate& end) const = 0;
};