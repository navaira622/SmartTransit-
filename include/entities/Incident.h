#pragma once

#include <fstream>
#include "utilities/CustomString.h"

class Incident {
private:
    int m_id;
    bool m_resolved;
    bool m_escalated;
    CustomString m_escalationReason;

public:
    Incident();
    explicit Incident(int id);

    // getters
    int getId() const;

    bool isResolved() const;
    bool isEscalated() const;

    CustomString getEscalationReason() const;

    // setters
    void setResolved(bool status);
    void setEscalated(bool status);
    void setEscalationReason(const CustomString& reason);

    // persistence
    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);
};