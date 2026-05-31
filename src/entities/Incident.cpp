#include "entities/Incident.h"

// ================= CONSTRUCTORS =================

Incident::Incident()
    : m_id(0),
    m_resolved(false),
    m_escalated(false),
    m_escalationReason("") {}

Incident::Incident(int id)
    : m_id(id),
    m_resolved(false),
    m_escalated(false),
    m_escalationReason("") {}

// ================= GETTERS =================

int Incident::getId() const {
    return m_id;
}

bool Incident::isResolved() const {
    return m_resolved;
}

bool Incident::isEscalated() const {
    return m_escalated;
}

CustomString Incident::getEscalationReason() const {
    return m_escalationReason;
}

// ================= SETTERS =================

void Incident::setResolved(bool status) {
    m_resolved = status;
}

void Incident::setEscalated(bool status) {
    m_escalated = status;
}

void Incident::setEscalationReason(const CustomString& reason) {
    m_escalationReason = reason;
}

// ================= SERIALIZATION (BINARY SAFE) =================

void Incident::serialize(std::ofstream& out) const
{
    out.write((char*)&m_id, sizeof(m_id));
    out.write((char*)&m_resolved, sizeof(m_resolved));
    out.write((char*)&m_escalated, sizeof(m_escalated));

    int len = m_escalationReason.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_escalationReason.c_str(), len);
}

// ================= DESERIALIZATION (SAFE) =================

void Incident::deserialize(std::ifstream& in)
{
    in.read((char*)&m_id, sizeof(m_id));
    in.read((char*)&m_resolved, sizeof(m_resolved));
    in.read((char*)&m_escalated, sizeof(m_escalated));

    int len = 0;
    in.read((char*)&len, sizeof(len));

    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';

    m_escalationReason = CustomString(buffer);

    delete[] buffer;
}