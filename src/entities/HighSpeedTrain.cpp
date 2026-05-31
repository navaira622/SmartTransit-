#include "entities/HighSpeedTrain.h"

HighSpeedTrain::HighSpeedTrain()
    : MetroTrain(),
    m_maxOperatingSpeedKmh(0),
    m_tiltAngle(0),
    m_signalClass("STANDARD") {}

HighSpeedTrain::HighSpeedTrain(double maxSpeed, double tilt, const CustomString& signal)
    : MetroTrain(),
    m_maxOperatingSpeedKmh(maxSpeed),
    m_tiltAngle(tilt),
    m_signalClass(signal) {}

double HighSpeedTrain::getFuelCostPerKm() const {
    return MetroTrain::getFuelCostPerKm();
}

CustomString HighSpeedTrain::getVehicleCategory() const {
    return "HighSpeedTrain";
}

bool HighSpeedTrain::performDailyCheck()  {
    return MetroTrain::performDailyCheck()
    && m_maxOperatingSpeedKmh <= 350
        && m_tiltAngle >= 0
        && m_tiltAngle <= 10;
}

double HighSpeedTrain::calculateEmissions(double km)  {
    return 0.0;
}