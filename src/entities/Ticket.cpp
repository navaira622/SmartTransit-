#include "entities/Ticket.h"

// ================= CONSTRUCTOR =================

Ticket::Ticket()
    : Entity(),
    m_passengerId(0),
    m_tripId(0),
    m_fareAmount(0.0),
    m_validated(false) {}

// ================= GETTERS =================

int Ticket::getPassengerId() const { return m_passengerId; }
int Ticket::getTripId() const { return m_tripId; }
double Ticket::getFareAmount() const { return m_fareAmount; }
bool Ticket::isValidated() const { return m_validated; }

// ================= SETTERS =================

void Ticket::setPassengerId(int id) { m_passengerId = id; }
void Ticket::setTripId(int id) { m_tripId = id; }
void Ticket::setFareAmount(double fare) { m_fareAmount = fare; }
void Ticket::setValidated(bool v) { m_validated = v; }

// ================= ENTITY OVERRIDES =================

CustomString Ticket::toString() const {
    return CustomString("Ticket ID: ") + CustomString(std::to_string(getId()).c_str());
}

CustomString Ticket::getEntityType() const {
    return CustomString("Ticket");
}

// ================= SERIALIZATION (BINARY FIXED) =================

void Ticket::serialize(std::ofstream& out) const
{
    // Entity ID
    out.write((char*)&m_id, sizeof(m_id));

    // Passenger + Trip
    out.write((char*)&m_passengerId, sizeof(m_passengerId));
    out.write((char*)&m_tripId, sizeof(m_tripId));

    // Fare
    out.write((char*)&m_fareAmount, sizeof(m_fareAmount));

    // Boolean (safe cast)
    out.write((char*)&m_validated, sizeof(m_validated));
}

// ================= DESERIALIZATION =================

void Ticket::deserialize(std::ifstream& in)
{
    in.read((char*)&m_id, sizeof(m_id));

    in.read((char*)&m_passengerId, sizeof(m_passengerId));
    in.read((char*)&m_tripId, sizeof(m_tripId));

    in.read((char*)&m_fareAmount, sizeof(m_fareAmount));

    in.read((char*)&m_validated, sizeof(m_validated));
}