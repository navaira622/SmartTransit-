#include "entities/Passenger.h"

// ---------------- Constructors ----------------

Passenger::Passenger()
    : Entity(),
    m_passengerId(0),
    m_name("Unknown"),
    m_contactNumber("N/A"),
    m_loyaltyPoints(0) {}

Passenger::Passenger(int id, const CustomString& name, const CustomString& contact)
    : Entity(),
    m_passengerId(id),
    m_name(name),
    m_contactNumber(contact),
    m_loyaltyPoints(0) {}

Passenger::Passenger(const Passenger& other)
    : Entity(other),
    m_passengerId(other.m_passengerId),
    m_name(other.m_name),
    m_contactNumber(other.m_contactNumber),
    m_loyaltyPoints(other.m_loyaltyPoints),
    m_travelHistory(other.m_travelHistory) {}

Passenger::~Passenger() {}

// ---------------- Getters ----------------

int Passenger::getPassengerId() const { return m_passengerId; }
CustomString Passenger::getName() const { return m_name; }
CustomString Passenger::getContactNumber() const { return m_contactNumber; }
int Passenger::getLoyaltyPoints() const { return m_loyaltyPoints; }

const LinkedList<int>& Passenger::getTravelHistory() const {
    return m_travelHistory;
}

// ---------------- Setters ----------------

void Passenger::setName(const CustomString& name) {
    m_name = name;
}

void Passenger::setContactNumber(const CustomString& contact) {
    m_contactNumber = contact;
}

// ---------------- Business Logic ----------------

void Passenger::addLoyaltyPoints(int points) {
    m_loyaltyPoints += points;
}

bool Passenger::redeemPoints(int points) {
    if (m_loyaltyPoints >= points) {
        m_loyaltyPoints -= points;
        return true;
    }
    return false;
}

void Passenger::addTripToHistory(int tripId) {
    m_travelHistory.append(tripId);
}

// ---------------- ENTITY OVERRIDES ----------------

CustomString Passenger::toString() const {
    return CustomString("Passenger: ") + m_name;
}

CustomString Passenger::getEntityType() const {
    return CustomString("Passenger");
}

// ---------------- SERIALIZATION (BINARY FIXED) ----------------

void Passenger::serialize(std::ofstream& out) const
{
    // ID
    out.write((char*)&m_passengerId, sizeof(m_passengerId));

    int len;

    // name
    len = m_name.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_name.c_str(), len);

    // contact
    len = m_contactNumber.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_contactNumber.c_str(), len);

    // loyalty
    out.write((char*)&m_loyaltyPoints, sizeof(m_loyaltyPoints));

    // history size
    int size = m_travelHistory.size();
    out.write((char*)&size, sizeof(size));

    for (int i = 0; i < size; i++) {
        int tripId = m_travelHistory[i];
        out.write((char*)&tripId, sizeof(tripId));
    }
}

// ---------------- DESERIALIZATION ----------------

void Passenger::deserialize(std::ifstream& in)
{
    in.read((char*)&m_passengerId, sizeof(m_passengerId));

    int len;
    char* buffer;

    // name
    in.read((char*)&len, sizeof(len));
    buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_name = CustomString(buffer);
    delete[] buffer;

    // contact
    in.read((char*)&len, sizeof(len));
    buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_contactNumber = CustomString(buffer);
    delete[] buffer;

    // loyalty
    in.read((char*)&m_loyaltyPoints, sizeof(m_loyaltyPoints));

    // history
    int size;
    in.read((char*)&size, sizeof(size));

    m_travelHistory.clear();

    for (int i = 0; i < size; i++) {
        int tripId;
        in.read((char*)&tripId, sizeof(tripId));
        m_travelHistory.append(tripId);
    }
}

// ---------------- OUTPUT ----------------

std::ostream& operator<<(std::ostream& os, const Passenger& p)
{
    os << "Passenger ID: " << p.m_passengerId
       << " | Name: " << p.m_name.c_str();
    return os;
}