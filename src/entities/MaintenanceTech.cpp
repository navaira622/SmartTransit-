#include "entities/MaintenanceTech.h"

MaintenanceTech::MaintenanceTech()
    : m_specialisation(""), m_jobsCompletedThisMonth(0)
{
}

MaintenanceTech::MaintenanceTech(const CustomString& firstName,
                                 const CustomString& lastName,
                                 const CustomString& specialisation)
    : m_specialisation(specialisation),
      m_jobsCompletedThisMonth(0)
{
    m_firstName = firstName;
    m_lastName = lastName;
}

void MaintenanceTech::completeJob()
{
    m_jobsCompletedThisMonth++;
}

CustomString MaintenanceTech::toString() const
{
    return "MaintenanceTech";
}

CustomString MaintenanceTech::getEntityType() const
{
    return "MaintenanceTech";
}

void MaintenanceTech::serialize(std::ofstream& out) const
{
}

void MaintenanceTech::deserialize(std::ifstream& in)
{
}
