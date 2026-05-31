#include "entities/RideHailCar.h"

RideHailCar::RideHailCar()
    : m_driverRating(0), m_tripCount(0), m_surgeMultiplier(1.0) {}

RideHailCar::RideHailCar(const RideHailCar& other)
    : Vehicle(other),
    m_driverRating(other.m_driverRating),
    m_tripCount(other.m_tripCount),
    m_surgeMultiplier(other.m_surgeMultiplier) {}

RideHailCar& RideHailCar::operator=(const RideHailCar& other) {
    if (this != &other) {
        Vehicle::operator=(other);
        m_driverRating = other.m_driverRating;
        m_tripCount = other.m_tripCount;
        m_surgeMultiplier = other.m_surgeMultiplier;
    }
    return *this;
}

double RideHailCar::getFuelCostPerKm() const {
    return 1.2 * m_surgeMultiplier;
}

CustomString RideHailCar::getVehicleCategory() const {
    return CustomString("RideHailCar");
}

bool RideHailCar::performDailyCheck() {
    return m_driverRating > 0;
}

double RideHailCar::calculateEmissions(double km) {
    return km * 0.2;
}

CustomString RideHailCar::toString() const {
    return CustomString("RideHailCar");
}

CustomString RideHailCar::getEntityType() const {
    return CustomString("Vehicle");
}

void RideHailCar::serialize(std::ofstream&) const {}

void RideHailCar::deserialize(std::ifstream&) {}