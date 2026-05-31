#pragma once

#include "datastructs/DynamicArray.h"
#include "utilities/CustomString.h"
#include "entities/Trip.h"
#include "controllers/FileController.h"

class TripController {
private:
    static TripController* instance;
    DynamicArray<Trip*> m_trips;

    TripController();

public:
    static TripController& getInstance();
    ~TripController();

    // ================= CORE =================
    void createTrip(Trip* trip);
    bool cancelTrip(int tripId);
    bool startTrip(int tripId);
    bool endTrip(int tripId);

    Trip* findTripById(int tripId) const;
    DynamicArray<Trip*> getAllTrips() const;
    int getTotalTrips() const;

    // ================= MAINTENANCE =================
    void clearTrips();

    // ================= PERSISTENCE =================
    void saveTrips();
    void loadTrips();
};