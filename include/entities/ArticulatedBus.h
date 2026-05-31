#pragma once

#include "entities/CityBus.h"
#include "utilities/CustomString.h"

class ArticulatedBus : public CityBus {
private:
    int m_secondSegmentCapacity;
    double m_jointAngle;

public:
    ArticulatedBus();
    ArticulatedBus(int secondCap, double angle);

    ~ArticulatedBus() override = default;

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;
    bool performDailyCheck() override;
    double calculateEmissions(double km) override;
};