#include "entities/Conductor.h"

Conductor::Conductor()
    : m_assignedBusId(0),
      m_ticketsSoldToday(0),
      m_cashCollectedToday(0.0)
{
}

Conductor::Conductor(const CustomString& firstName,
                     const CustomString& lastName,
                     int assignedBusId)
    : m_assignedBusId(assignedBusId),
      m_ticketsSoldToday(0),
      m_cashCollectedToday(0.0)
{
    m_firstName = firstName;
    m_lastName = lastName;
}

void Conductor::sellTicket(double amount)
{
    m_ticketsSoldToday++;
    m_cashCollectedToday += amount;
}

void Conductor::resetDailySales()
{
    m_ticketsSoldToday = 0;
    m_cashCollectedToday = 0.0;
}

CustomString Conductor::toString() const
{
    return "Conductor";
}

CustomString Conductor::getEntityType() const
{
    return "Conductor";
}

void Conductor::serialize(std::ofstream& out) const
{
}

void Conductor::deserialize(std::ifstream& in)
{
}
