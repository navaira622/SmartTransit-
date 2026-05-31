#pragma once

#include "entities/Vehicle.h"
#include "utilities/CustomString.h"

class CityBus : public Vehicle {
protected:
    CustomString m_busNumber;
    int m_routeId;
    bool m_isAirConditioned;
    int m_nextStopId;

public:
    CityBus();
    virtual ~CityBus() = default;

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;
    bool performDailyCheck() override;
    double calculateEmissions(double km) override;
};