#include "entities/FreightTruck.h"
#include <fstream>

FreightTruck::FreightTruck()
    : Vehicle(),
    m_cargoWeightKg(0.0),
    m_maxPayloadKg(0.0),
    m_requiresRefrigeration(false)
{
}

FreightTruck::FreightTruck(const FreightTruck& other)
    : Vehicle(other),
    m_cargoWeightKg(other.m_cargoWeightKg),
    m_maxPayloadKg(other.m_maxPayloadKg),
    m_cargoType(other.m_cargoType),
    m_requiresRefrigeration(other.m_requiresRefrigeration)
{
}

FreightTruck& FreightTruck::operator=(const FreightTruck& other)
{
    if (this != &other)
    {
        m_registrationNo = other.m_registrationNo;
        m_make = other.m_make;
        m_model = other.m_model;
        m_passengerCapacity = other.m_passengerCapacity;
        m_currentPassengers = other.m_currentPassengers;
        m_currentPosition = other.m_currentPosition;

        m_cargoWeightKg = other.m_cargoWeightKg;
        m_maxPayloadKg = other.m_maxPayloadKg;
        m_cargoType = other.m_cargoType;
        m_requiresRefrigeration = other.m_requiresRefrigeration;
    }
    return *this;
}

double FreightTruck::getFuelCostPerKm() const
{
    double base = 3.0;

    double loadFactor = (m_maxPayloadKg > 0)
                            ? (m_cargoWeightKg / m_maxPayloadKg)
                            : 1.0;

    return base + (loadFactor * 2.0);
}

CustomString FreightTruck::getVehicleCategory() const
{
    return CustomString("FreightTruck");
}
bool FreightTruck::performDailyCheck()
{
    return m_cargoWeightKg <= m_maxPayloadKg;
}

double FreightTruck::calculateEmissions(double km)
{
    double baseEmission = 3.5;

    if (m_requiresRefrigeration)
        baseEmission += 0.8;

    return km * baseEmission;
}

CustomString FreightTruck::toString() const
{
    return CustomString("FreightTruck");
}

CustomString FreightTruck::getEntityType() const
{
    return CustomString("Vehicle");
}

void FreightTruck::serialize(std::ofstream& out) const
{
    Vehicle::serialize(out);
    out.write(reinterpret_cast<const char*>(&m_cargoWeightKg), sizeof(m_cargoWeightKg));
    out.write(reinterpret_cast<const char*>(&m_maxPayloadKg), sizeof(m_maxPayloadKg));
    int len = m_cargoType.length();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(m_cargoType.c_str(), len);
    out.write(reinterpret_cast<const char*>(&m_requiresRefrigeration), sizeof(m_requiresRefrigeration));
}

void FreightTruck::deserialize(std::ifstream& in)
{
    Vehicle::deserialize(in);
    in.read(reinterpret_cast<char*>(&m_cargoWeightKg), sizeof(m_cargoWeightKg));
    in.read(reinterpret_cast<char*>(&m_maxPayloadKg), sizeof(m_maxPayloadKg));
    int len = 0;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_cargoType = CustomString(buffer);
    delete[] buffer;
    in.read(reinterpret_cast<char*>(&m_requiresRefrigeration), sizeof(m_requiresRefrigeration));
}
