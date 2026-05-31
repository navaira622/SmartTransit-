#pragma once

#include "entities/StaffMember.h"
#include "datastructs/DynamicArray.h"
#include "utilities/CustomString.h"

class StaffController {
private:
    DynamicArray<StaffMember*> m_staff;

public:
    StaffController();
    ~StaffController();

    void addStaff(StaffMember* member);
    bool removeStaff(const CustomString& employeeId);

    StaffMember* findStaffById(const CustomString& employeeId) const;

    int getTotalStaff() const;

    // EXTRA (for project marks)
    DynamicArray<StaffMember*> getAllDrivers() const;
    DynamicArray<StaffMember*> getAllByRole(int role) const;
};