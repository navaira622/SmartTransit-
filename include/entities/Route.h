#pragma once

#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"
#include "datastructs/LinkedList.h"
#include "entities/Stop.h"
#include <fstream>

class Route {
private:
    int m_routeId;
    CustomString m_routeName;

    LinkedList<Stop*> m_stops;

    double m_totalDistanceKm;
    int m_frequencyMinutes;
    bool m_isActive;

public:
    Route();
    Route(int id, const CustomString& name);
    Route(const Route& other);
    ~Route();

    // Getters
    int getRouteId() const;
    int getId() const;
    CustomString getRouteName() const;

    LinkedList<Stop*> getStops() const;
    double getTotalDistanceKm() const;
    int getTotalStops() const;
    int getFrequencyMinutes() const;
    bool isActive() const;

    // Setters
    void setRouteId(int id);
    void setRouteName(const CustomString& name);
    void setFrequency(int minutes);
    void setActive(bool active);

    // Stop management
    void addStop(Stop* stop);
    bool removeStop(int stopId);
    Stop* findStop(int stopId) const;

    void recalculateDistance();

    // ================= MODULE 8 =================
    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);
};