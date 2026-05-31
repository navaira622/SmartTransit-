#pragma once

#include "utilities/CustomTime.h"
#include <fstream>
#include <iostream>

enum class TripStatus
{
    SCHEDULED,
    IN_PROGRESS,
    COMPLETED,
    CANCELLED
};

class Trip
{
private:
    int m_tripId;
    int m_vehicleId;
    int m_driverId;
    int m_routeId;

    CustomTime m_startTime;
    CustomTime m_actualStartTime;
    CustomTime m_endTime;

    int m_passengersBoardedTotal;
    TripStatus m_status;
    int m_delayMinutes;

public:
    Trip();
    Trip(int tripId, int vehicleId, int driverId, int routeId, const CustomTime& startTime);
    Trip(const Trip& other);
    ~Trip();

    int getTripId() const;
    int getVehicleId() const;
    int getDriverId() const;
    int getRouteId() const;

    CustomTime getStartTime() const;
    CustomTime getActualStartTime() const;
    CustomTime getEndTime() const;

    int getPassengersBoardedTotal() const;
    TripStatus getStatus() const;
    int getDelayMinutes() const;

    void setActualStartTime(const CustomTime& actualStartTime);
    void setEndTime(const CustomTime& endTime);
    void setStatus(TripStatus status);
    void setDelayMinutes(int delayMinutes);

    void addPassengers(int count);

    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);

    friend std::ostream& operator<<(std::ostream& os, const Trip& trip);
};