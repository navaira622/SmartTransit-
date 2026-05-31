#include "entities/CityBus.h"

CityBus::CityBus()
    : Vehicle(),
    m_routeId(0),
    m_isAirConditioned(false),
    m_nextStopId(0) {}

double CityBus::getFuelCostPerKm() const {
    return 2.5; // base bus cost
}

CustomString CityBus::getVehicleCategory() const {
    return "CityBus";
}
bool CityBus::performDailyCheck()
{
    return true;
}

double CityBus::calculateEmissions(double km)
{
    return km * 0.9;
}