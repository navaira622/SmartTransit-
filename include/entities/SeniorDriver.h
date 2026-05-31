#pragma once

#include "Driver.h"
#include "datastructs/DynamicArray.h"
#include "utilities/CustomString.h"

class SeniorDriver : public Driver {
private:
    int m_menteeCount;
    DynamicArray<CustomString> m_awardsList;

public:
    SeniorDriver();
    SeniorDriver(int mentees);

    void addAward(const CustomString& award);

    CustomString getEntityType() const override;
    double calculateMonthlySalary() const override;
};