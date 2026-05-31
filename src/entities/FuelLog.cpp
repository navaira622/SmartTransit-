#include "entities/FuelLog.h"

FuelLog::FuelLog()
    : m_logId(0),
      m_vehicleId(0),
      m_litresFilled(0),
      m_costPerLitre(0),
      m_totalCost(0),
      m_odometer(0)
{
}

FuelLog::FuelLog(int logId,
                 int vehicleId,
                 double litresFilled,
                 double costPerLitre,
                 double odometer,
                 const CustomDate& fillDate)
    : m_logId(logId),
      m_vehicleId(vehicleId),
      m_litresFilled(litresFilled),
      m_costPerLitre(costPerLitre),
      m_odometer(odometer),
      m_fillDate(fillDate)
{
    calculateTotalCost();
}

int FuelLog::getLogId() const
{
    return m_logId;
}

int FuelLog::getVehicleId() const
{
    return m_vehicleId;
}

double FuelLog::getLitresFilled() const
{
    return m_litresFilled;
}

double FuelLog::getCostPerLitre() const
{
    return m_costPerLitre;
}

double FuelLog::getTotalCost() const
{
    return m_totalCost;
}

double FuelLog::getOdometer() const
{
    return m_odometer;
}

CustomDate FuelLog::getFillDate() const
{
    return m_fillDate;
}

void FuelLog::calculateTotalCost()
{
    m_totalCost = m_litresFilled * m_costPerLitre;
}

// REQUIRED: operator*
double FuelLog::operator*() const
{
    return m_litresFilled * m_costPerLitre;
}

std::ostream& operator<<(std::ostream& os, const FuelLog& log)
{
    os << "FuelLog ID: " << log.m_logId
       << ", Vehicle ID: " << log.m_vehicleId
       << ", Total Cost: " << log.m_totalCost;

    return os;
}
