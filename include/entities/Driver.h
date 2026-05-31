#pragma once

#include "entities/StaffMember.h"
#include <fstream>

class Driver : public StaffMember {
private:
    CustomString m_licenseClass;
    int m_assignedVehicleId;

    double m_hoursThisWeek;
    int m_incidentCount;

public:
    Driver();

    Driver(const CustomString& first,
           const CustomString& last,
           const CustomString& empId,
           double salary,
           const CustomString& license,
           int vehicleId);

    // getters
    double getHoursThisWeek() const;
    int getIncidentCount() const;
    int getAssignedVehicleId() const;

    //  REQUIRED for polymorphism
    CustomString getStaffType() const override;

    // overrides
    CustomString toString() const override;
    CustomString getEntityType() const override;

    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;

    double calculateMonthlySalary() const override;
};