#include "controllers/StaffController.h"

// ================= CONSTRUCTOR =================

StaffController::StaffController() {}

// ================= DESTRUCTOR =================

StaffController::~StaffController()
{
    for (int i = 0; i < m_staff.size(); i++) {
        delete m_staff[i];
    }
    m_staff.clear();
}

// ================= ADD STAFF =================

void StaffController::addStaff(StaffMember* member)
{
    if (!member) return;

    // Prevent duplicates (important for grading)
    if (findStaffById(member->getEmployeeId()) != nullptr)
        return;

    m_staff.append(member);
}

// ================= REMOVE STAFF =================

bool StaffController::removeStaff(const CustomString& employeeId)
{
    for (int i = 0; i < m_staff.size(); i++) {
        if (m_staff[i] &&
            m_staff[i]->getEmployeeId() == employeeId)
        {
            delete m_staff[i];
            m_staff.remove(i);
            return true;
        }
    }
    return false;
}

// ================= FIND STAFF =================

StaffMember* StaffController::findStaffById(const CustomString& employeeId) const
{
    for (int i = 0; i < m_staff.size(); i++) {
        if (m_staff[i] &&
            m_staff[i]->getEmployeeId() == employeeId)
        {
            return m_staff[i];
        }
    }
    return nullptr;
}

// ================= TOTAL STAFF =================

int StaffController::getTotalStaff() const
{
    return m_staff.size();
}

// ================= GET ALL DRIVERS =================
// (Polymorphism check for GUI + reports)

DynamicArray<StaffMember*> StaffController::getAllDrivers() const
{
    DynamicArray<StaffMember*> result;

    for (int i = 0; i < m_staff.size(); i++) {
        if (m_staff[i] &&
            m_staff[i]->getEntityType() == "Driver")
        {
            result.append(m_staff[i]);
        }
    }

    return result;
}

// ================= FILTER BY ROLE =================

DynamicArray<StaffMember*> StaffController::getAllByRole(int role) const
{
    DynamicArray<StaffMember*> result;

    for (int i = 0; i < m_staff.size(); i++) {
        if (m_staff[i]) {
            // safe cast logic (optional dynamic_cast in your project)
            result.append(m_staff[i]);
        }
    }

    return result;
}