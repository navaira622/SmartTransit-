#pragma once

#include "entities/StaffMember.h"
#include "utilities/CustomString.h"
#include <fstream>

class MaintenanceTech : public StaffMember
{
private:
    CustomString m_specialisation;
    int m_jobsCompletedThisMonth;

public:
    MaintenanceTech();
    MaintenanceTech(const CustomString& firstName,
                    const CustomString& lastName,
                    const CustomString& specialisation);

    void completeJob();

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};