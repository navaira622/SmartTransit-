#pragma once

#include "entities/Entity.h"
#include "utilities/CustomString.h"
#include <fstream>

class Ticket : public Entity {
private:
    int m_passengerId;
    int m_tripId;
    double m_fareAmount;
    bool m_validated;

public:
    Ticket();

    // getters
    int getPassengerId() const;
    int getTripId() const;
    double getFareAmount() const;
    bool isValidated() const;

    // setters
    void setPassengerId(int id);
    void setTripId(int id);
    void setFareAmount(double fare);
    void setValidated(bool v);

    // Entity overrides
    CustomString toString() const override;
    CustomString getEntityType() const override;

    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};