#include "entities/ArticulatedBus.h"

ArticulatedBus::ArticulatedBus()
    : CityBus(),
    m_secondSegmentCapacity(0),
    m_jointAngle(0.0) {}

ArticulatedBus::ArticulatedBus(int secondCap, double angle)
    : CityBus(),
    m_secondSegmentCapacity(secondCap),
    m_jointAngle(angle) {}

double ArticulatedBus::getFuelCostPerKm() const {
    return CityBus::getFuelCostPerKm() * 1.25;
}

CustomString ArticulatedBus::getVehicleCategory() const {
    return "ArticulatedBus";
}
bool ArticulatedBus::performDailyCheck()
{
    return CityBus::performDailyCheck()
    && m_jointAngle >= 0.0
        && m_jointAngle <= 45.0;
}

double ArticulatedBus::calculateEmissions(double km)
{
    return CityBus::calculateEmissions(km) * 1.2;
}
