#pragma once
#include "entities/StaffMember.h"

class Conductor : public StaffMember
{
private:
    int m_assignedBusId;
    int m_ticketsSoldToday;
    double m_cashCollectedToday;

public:
    Conductor();
    Conductor(const CustomString& firstName,
              const CustomString& lastName,
              int assignedBusId);

    void sellTicket(double amount);
    void resetDailySales();

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};