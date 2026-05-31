#pragma once

#include "MetroTrain.h"

class HighSpeedTrain : public MetroTrain {
private:
    double m_maxOperatingSpeedKmh;
    double m_tiltAngle;
    CustomString m_signalClass;

public:
    HighSpeedTrain();
    HighSpeedTrain(double maxSpeed, double tilt, const CustomString& signal);

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;

    bool performDailyCheck() override;
    double calculateEmissions(double km) override;
};