#pragma once

#include "utilities/CustomDate.h"
#include <iostream>

class FuelLog
{
private:
    int m_logId;
    int m_vehicleId;
    double m_litresFilled;
    double m_costPerLitre;
    double m_totalCost;
    double m_odometer;
    CustomDate m_fillDate;

public:
    FuelLog();

    FuelLog(int logId,
            int vehicleId,
            double litresFilled,
            double costPerLitre,
            double odometer,
            const CustomDate& fillDate);

    int getLogId() const;
    int getVehicleId() const;
    double getLitresFilled() const;
    double getCostPerLitre() const;
    double getTotalCost() const;
    double getOdometer() const;
    CustomDate getFillDate() const;

    void calculateTotalCost();

    // REQUIRED OPERATOR
    double operator*() const;

    friend std::ostream& operator<<(std::ostream& os, const FuelLog& log);
};