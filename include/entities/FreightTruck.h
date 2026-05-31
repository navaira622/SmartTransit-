#pragma once

#include "Vehicle.h"
#include "utilities/CustomString.h"

class FreightTruck : public Vehicle
{
private:
    double m_cargoWeightKg;
    double m_maxPayloadKg;
    CustomString m_cargoType;
    bool m_requiresRefrigeration;

public:
    FreightTruck();
    FreightTruck(const FreightTruck& other);
    FreightTruck& operator=(const FreightTruck& other);

    ~FreightTruck() override = default;

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;

    bool performDailyCheck() override;
    double calculateEmissions(double km) override;

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};