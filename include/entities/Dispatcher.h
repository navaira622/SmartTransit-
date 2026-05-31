#pragma once

#include "entities/StaffMember.h"
#include "utilities/CustomString.h"
#include <fstream>

class Dispatcher : public StaffMember
{
private:
    int m_activeDeployments;
    CustomString m_zoneId;

public:
    Dispatcher();
    Dispatcher(const CustomString& firstName,
               const CustomString& lastName,
               const CustomString& zoneId);

    void assignDeployment();
    void completeDeployment();

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};