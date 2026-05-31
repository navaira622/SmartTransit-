#include "entities/Driver.h"

// ================= CONSTRUCTORS =================

Driver::Driver()
    : StaffMember(),
    m_licenseClass(""),
    m_assignedVehicleId(-1),
    m_hoursThisWeek(0),
    m_incidentCount(0) {}

Driver::Driver(const CustomString& first,
               const CustomString& last,
               const CustomString& empId,
               double salary,
               const CustomString& license,
               int vehicleId)
    : StaffMember(),
    m_licenseClass(license),
    m_assignedVehicleId(vehicleId),
    m_hoursThisWeek(0),
    m_incidentCount(0)
{
    m_firstName = first;
    m_lastName = last;
    m_employeeId = empId;
    m_baseSalary = salary;
}

// ================= BUSINESS LOGIC =================

double Driver::calculateMonthlySalary() const {
    return m_baseSalary + (m_incidentCount * 50);
}

double Driver::getHoursThisWeek() const {
    return m_hoursThisWeek;
}

int Driver::getIncidentCount() const {
    return m_incidentCount;
}

int Driver::getAssignedVehicleId() const {
    return m_assignedVehicleId;
}

// ================= TYPE INFO =================

CustomString Driver::getStaffType() const {
    return CustomString("Driver");
}

CustomString Driver::toString() const {
    return CustomString("Driver: ") + m_employeeId;
}

CustomString Driver::getEntityType() const {
    return CustomString("Driver");
}

// ================= SERIALIZATION =================

void Driver::serialize(std::ofstream& out) const
{
    // First write TYPE (for polymorphism)
    CustomString type = getStaffType();
    int len = type.length();
    out.write((char*)&len, sizeof(len));
    out.write(type.c_str(), len);

    // Then base class (StaffMember)
    StaffMember::serialize(out);

    //Then Driver-specific fields

    // license class
    len = m_licenseClass.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_licenseClass.c_str(), len);

    // vehicle id
    out.write((char*)&m_assignedVehicleId, sizeof(m_assignedVehicleId));

    // hours
    out.write((char*)&m_hoursThisWeek, sizeof(m_hoursThisWeek));

    // incidents
    out.write((char*)&m_incidentCount, sizeof(m_incidentCount));
}

// ================= DESERIALIZATION =================

void Driver::deserialize(std::ifstream& in)
{
    // TYPE already handled in FileController

    // First load base class
    StaffMember::deserialize(in);

    int len;

    // license class
    in.read((char*)&len, sizeof(len));
    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_licenseClass = CustomString(buffer);
    delete[] buffer;

    // vehicle id
    in.read((char*)&m_assignedVehicleId, sizeof(m_assignedVehicleId));

    // hours
    in.read((char*)&m_hoursThisWeek, sizeof(m_hoursThisWeek));

    // incidents
    in.read((char*)&m_incidentCount, sizeof(m_incidentCount));
}