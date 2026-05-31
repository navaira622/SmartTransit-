#include "entities/ElectricScooter.h"
#include "utilities/CustomString.h"

ElectricScooter::ElectricScooter()
    : Vehicle(),
    m_batteryLevelPercent(100),
    m_dockingStationId(-1)
{
}

ElectricScooter::ElectricScooter(const ElectricScooter& other)
    : Vehicle(other),
    m_batteryLevelPercent(other.m_batteryLevelPercent),
    m_dockingStationId(other.m_dockingStationId)
{
}

ElectricScooter& ElectricScooter::operator=(const ElectricScooter& other)
{
    if (this != &other)
    {
        Vehicle::operator=(other);
        m_batteryLevelPercent = other.m_batteryLevelPercent;
        m_dockingStationId = other.m_dockingStationId;
    }
    return *this;
}

double ElectricScooter::getFuelCostPerKm() const
{
    return 0.2;
}

CustomString ElectricScooter::getVehicleCategory() const
{
    return CustomString("ElectricScooter");
}

bool ElectricScooter::performDailyCheck()
{
    return m_batteryLevelPercent > 20;
}

double ElectricScooter::calculateEmissions(double km)
{
    return 0.0;
}
CustomString ElectricScooter::toString() const
{
    return "ElectricScooter";
}

CustomString ElectricScooter::getEntityType() const
{
    return "ElectricScooter";
}

void ElectricScooter::serialize(std::ofstream& out) const
{
}

void ElectricScooter::deserialize(std::ifstream& in)
{

}
