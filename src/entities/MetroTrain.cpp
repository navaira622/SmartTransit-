#include "entities/MetroTrain.h"
#include <fstream>

// Constructor
MetroTrain::MetroTrain()
    : Vehicle(),
    m_lineId(0),
    m_carriageCount(0),
    m_maxSpeed(0.0),
    m_isUnderground(false)
{
}

MetroTrain::MetroTrain(const CustomString& id,
                       const CustomString& model,
                       int lineId,
                       int carriageCount,
                       double maxSpeed,
                       bool underground)
    : Vehicle(),
    m_lineId(lineId),
    m_carriageCount(carriageCount),
    m_maxSpeed(maxSpeed),
    m_isUnderground(underground)
{
    m_registrationNo = id;
    m_model = model;
}

// Getters
int MetroTrain::getLineId() const { return m_lineId; }
int MetroTrain::getCarriageCount() const { return m_carriageCount; }
double MetroTrain::getMaxSpeed() const { return m_maxSpeed; }
bool MetroTrain::getIsUnderground() const { return m_isUnderground; }

// Setters
void MetroTrain::setLineId(int id) { m_lineId = id; }
void MetroTrain::setCarriageCount(int count) { m_carriageCount = count; }
void MetroTrain::setMaxSpeed(double speed) { m_maxSpeed = speed; }
void MetroTrain::setIsUnderground(bool underground) { m_isUnderground = underground; }

// Core functions
double MetroTrain::getFuelCostPerKm() const
{
    return 2.5;
}

CustomString MetroTrain::getVehicleCategory() const
{
    return CustomString("MetroTrain");
}
bool MetroTrain::performDailyCheck()
{
    return (m_carriageCount > 0 && m_maxSpeed > 0);
}

double MetroTrain::calculateEmissions(double km)
{
    return 0.0;
}

// Polymorphism
CustomString MetroTrain::toString() const
{
    return CustomString("MetroTrain");
}

CustomString MetroTrain::getEntityType() const
{
    return CustomString("MetroTrain");
}

// Serialization
void MetroTrain::serialize(std::ofstream& out) const
{
    Vehicle::serialize(out);
    out.write(reinterpret_cast<const char*>(&m_lineId), sizeof(m_lineId));
    out.write(reinterpret_cast<const char*>(&m_carriageCount), sizeof(m_carriageCount));
    out.write(reinterpret_cast<const char*>(&m_maxSpeed), sizeof(m_maxSpeed));
    out.write(reinterpret_cast<const char*>(&m_isUnderground), sizeof(m_isUnderground));
}

void MetroTrain::deserialize(std::ifstream& in)
{
    Vehicle::deserialize(in);
    in.read(reinterpret_cast<char*>(&m_lineId), sizeof(m_lineId));
    in.read(reinterpret_cast<char*>(&m_carriageCount), sizeof(m_carriageCount));
    in.read(reinterpret_cast<char*>(&m_maxSpeed), sizeof(m_maxSpeed));
    in.read(reinterpret_cast<char*>(&m_isUnderground), sizeof(m_isUnderground));
}