#pragma once

#include "Vehicle.h"

class RideHailCar : public Vehicle
{
public:
    RideHailCar();
    RideHailCar(const RideHailCar& other);
    RideHailCar& operator=(const RideHailCar& other);

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;

    bool performDailyCheck() override;
    double calculateEmissions(double km) override;

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;

private:
    double m_driverRating;
    int m_tripCount;
    double m_surgeMultiplier;
};