#pragma once

#include "Vehicle.h"
#include "utilities/CustomString.h"

class ElectricScooter : public Vehicle
{
private:
    double m_batteryLevelPercent;
    int m_dockingStationId;

public:
    ElectricScooter();

    ElectricScooter(const ElectricScooter& other);
    ElectricScooter& operator=(const ElectricScooter& other);

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;

    bool performDailyCheck() override;
    double calculateEmissions(double km) override;

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;

    ~ElectricScooter() override = default;
};