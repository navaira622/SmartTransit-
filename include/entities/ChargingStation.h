#ifndef CHARGINGSTATION_H
#define CHARGINGSTATION_H

#include "utilities/GeoCoordinate.h"
#include "datastructs/DynamicArray.h"
#include <iostream>

class ChargingStation
{
private:
    int m_stationId;
    GeoCoordinate m_location;
    int m_totalSlots;
    int m_availableSlots;
    double m_powerOutputKW;
    DynamicArray<int> m_currentVehicles;

public:
    ChargingStation();

    ChargingStation(int stationId,
                    const GeoCoordinate& location,
                    int totalSlots,
                    double powerOutputKW);

    int getStationId() const;
    GeoCoordinate getLocation() const;
    int getTotalSlots() const;
    int getAvailableSlots() const;
    double getPowerOutputKW() const;

    void chargeVehicle(int vehicleId);
    void releaseVehicle(int vehicleId);

    bool hasAvailableSlot() const;

    friend std::ostream& operator<<(std::ostream& os,
                                    const ChargingStation& station);
};

#endif