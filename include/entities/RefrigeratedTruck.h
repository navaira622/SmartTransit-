#pragma once

#include "FreightTruck.h"

class RefrigeratedTruck : public FreightTruck {
private:
    double m_targetTempCelsius;
    double m_currentTempCelsius;

public:
    RefrigeratedTruck();
    RefrigeratedTruck(double target, double current);

    CustomString getVehicleCategory() const override;

    bool performDailyCheck() override;
    double calculateEmissions(double km) override;

    double getFuelCostPerKm() const override;

    void checkTempAlert() const;
};