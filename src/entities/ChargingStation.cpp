#include "entities/ChargingStation.h"

ChargingStation::ChargingStation()
    : m_stationId(0),
      m_totalSlots(0),
      m_availableSlots(0),
      m_powerOutputKW(0.0)
{
}

ChargingStation::ChargingStation(int stationId,
                                 const GeoCoordinate& location,
                                 int totalSlots,
                                 double powerOutputKW)
    : m_stationId(stationId),
      m_location(location),
      m_totalSlots(totalSlots),
      m_availableSlots(totalSlots),
      m_powerOutputKW(powerOutputKW)
{
}

int ChargingStation::getStationId() const
{
    return m_stationId;
}

GeoCoordinate ChargingStation::getLocation() const
{
    return m_location;
}

int ChargingStation::getTotalSlots() const
{
    return m_totalSlots;
}

int ChargingStation::getAvailableSlots() const
{
    return m_availableSlots;
}

double ChargingStation::getPowerOutputKW() const
{
    return m_powerOutputKW;
}

void ChargingStation::chargeVehicle(int vehicleId)
{
    if (m_availableSlots > 0)
    {
        m_currentVehicles.append(vehicleId);
        m_availableSlots--;
    }
}

void ChargingStation::releaseVehicle(int vehicleId)
{
    for (int i = 0; i < m_currentVehicles.size(); i++)
    {
        if (m_currentVehicles[i] == vehicleId)
        {
            m_currentVehicles.remove(i);
            m_availableSlots++;
            break;
        }
    }
}

bool ChargingStation::hasAvailableSlot() const
{
    return m_availableSlots > 0;
}

std::ostream& operator<<(std::ostream& os,
                         const ChargingStation& station)
{
    os << "Station ID: " << station.m_stationId
       << ", Available Slots: " << station.m_availableSlots;
    return os;
}
