#pragma once

#include "Vehicle.h"

class MetroTrain : public Vehicle
{
public:
    MetroTrain();
    MetroTrain(const CustomString& id,
               const CustomString& model,
               int lineId,
               int carriageCount,
               double maxSpeed,
               bool underground);

    int getLineId() const;
    int getCarriageCount() const;
    double getMaxSpeed() const;
    bool getIsUnderground() const;

    void setLineId(int id);
    void setCarriageCount(int count);
    void setMaxSpeed(double speed);
    void setIsUnderground(bool underground);

    double getFuelCostPerKm() const override;
    CustomString getVehicleCategory() const override;
    bool performDailyCheck() override;
    double calculateEmissions(double km) override;

    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;

private:
    int m_lineId;
    int m_carriageCount;
    double m_maxSpeed;
    bool m_isUnderground;
};