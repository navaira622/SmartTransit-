#pragma once
#include <fstream>

#include "entities/Person.h"
#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"

enum class StaffRole {
    DRIVER,
    CONDUCTOR,
    DISPATCHER,
    MAINTENANCE,
    TRAFFIC_CONTROLLER,
    ADMIN
};

class StaffMember : public Person {
protected:
    CustomString m_employeeId;
    CustomString m_department;
    StaffRole m_role;
    CustomDate m_joiningDate;
    double m_baseSalary;
    bool m_isOnDuty;
    CustomDate m_licenseExpiry;

public:
    StaffMember();

    virtual double calculateMonthlySalary() const = 0;

    int getYearsOfService() const;
    bool isLicenseValid() const;

    void clockIn();
    void clockOut();

    CustomString getEmployeeId() const;

    virtual CustomString toString() const override;
    virtual CustomString getEntityType() const override;
    virtual CustomString getStaffType() const = 0;

    // Binary serialization
    virtual void serialize(std::ofstream& out) const override;
    virtual void deserialize(std::ifstream& in) override;

    virtual ~StaffMember() = default;
};