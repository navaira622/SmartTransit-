#include "entities/StaffMember.h"

// Constructor
StaffMember::StaffMember()
    : Person(),
    m_employeeId(""),
    m_department(""),
    m_role(StaffRole::DRIVER),
    m_joiningDate(),
    m_baseSalary(0.0),
    m_isOnDuty(false),
    m_licenseExpiry() {}

// ---------------- LOGIC ----------------

int StaffMember::getYearsOfService() const {
    return CustomDate::today().getYear() - m_joiningDate.getYear();
}

bool StaffMember::isLicenseValid() const {
    return CustomDate::today() <= m_licenseExpiry;
}

void StaffMember::clockIn() {
    m_isOnDuty = true;
}

void StaffMember::clockOut() {
    m_isOnDuty = false;
}

CustomString StaffMember::getEmployeeId() const {
    return m_employeeId;
}

// ---------------- ENTITY INFO ----------------

CustomString StaffMember::toString() const {
    return CustomString("StaffMember: ") + m_employeeId;
}

CustomString StaffMember::getEntityType() const {
    return CustomString("StaffMember");
}

// ---------------- SERIALIZATION ----------------

void StaffMember::serialize(std::ofstream& out) const
{
    // WRITE TYPE FIRST for polymorphic restore.
    CustomString type = getStaffType();
    int len = type.length();
    out.write((char*)&len, sizeof(len));
    out.write(type.c_str(), len);

    // WRITE BASE DATA

    // ID
    out.write((char*)&m_id, sizeof(m_id));

    // employeeId
    len = m_employeeId.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_employeeId.c_str(), len);

    // department
    len = m_department.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_department.c_str(), len);

    // role
    int role = (int)m_role;
    out.write((char*)&role, sizeof(role));

    // joining date
    int d = m_joiningDate.getDay();
    int m = m_joiningDate.getMonth();
    int y = m_joiningDate.getYear();

    out.write((char*)&d, sizeof(d));
    out.write((char*)&m, sizeof(m));
    out.write((char*)&y, sizeof(y));

    // salary
    out.write((char*)&m_baseSalary, sizeof(m_baseSalary));

    // duty
    out.write((char*)&m_isOnDuty, sizeof(m_isOnDuty));

    // license expiry
    d = m_licenseExpiry.getDay();
    m = m_licenseExpiry.getMonth();
    y = m_licenseExpiry.getYear();

    out.write((char*)&d, sizeof(d));
    out.write((char*)&m, sizeof(m));
    out.write((char*)&y, sizeof(y));
}

void StaffMember::deserialize(std::ifstream& in)
{
    //TYPE already read in FileController

    // ID
    in.read((char*)&m_id, sizeof(m_id));

    int len;

    // employeeId
    in.read((char*)&len, sizeof(len));
    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_employeeId = CustomString(buffer);
    delete[] buffer;

    // department
    in.read((char*)&len, sizeof(len));
    buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_department = CustomString(buffer);
    delete[] buffer;

    // role
    int role;
    in.read((char*)&role, sizeof(role));
    m_role = (StaffRole)role;

    // joining date
    int d, m, y;
    in.read((char*)&d, sizeof(d));
    in.read((char*)&m, sizeof(m));
    in.read((char*)&y, sizeof(y));
    m_joiningDate = CustomDate(d, m, y);

    // salary
    in.read((char*)&m_baseSalary, sizeof(m_baseSalary));

    // duty
    in.read((char*)&m_isOnDuty, sizeof(m_isOnDuty));

    // license expiry
    in.read((char*)&d, sizeof(d));
    in.read((char*)&m, sizeof(m));
    in.read((char*)&y, sizeof(y));
    m_licenseExpiry = CustomDate(d, m, y);
}