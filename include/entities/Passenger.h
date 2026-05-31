#pragma once

#include "entities/Entity.h"
#include "utilities/CustomString.h"
#include "datastructs/LinkedList.h"
#include <fstream>
#include <iostream>

class Passenger : public Entity {
private:
    int m_passengerId;
    CustomString m_name;
    CustomString m_contactNumber;
    int m_loyaltyPoints;
    LinkedList<int> m_travelHistory;

public:
    Passenger();
    Passenger(int passengerId, const CustomString& name, const CustomString& contactNumber);
    Passenger(const Passenger& other);
    ~Passenger();

    int getPassengerId() const;
    CustomString getName() const;
    CustomString getContactNumber() const;
    int getLoyaltyPoints() const;

    const LinkedList<int>& getTravelHistory() const;

    void setName(const CustomString& name);
    void setContactNumber(const CustomString& contactNumber);

    void addLoyaltyPoints(int points);
    bool redeemPoints(int points);
    void addTripToHistory(int tripId);

    // Entity overrides (IMPORTANT for project)
    CustomString toString() const override;
    CustomString getEntityType() const override;

    // persistence
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;

    friend std::ostream& operator<<(std::ostream& os, const Passenger& passenger);
};