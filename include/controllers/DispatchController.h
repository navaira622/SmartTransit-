#pragma once

#include "entities/Vehicle.h"
#include "entities/Stop.h"
#include "datastructs/LinkedList.h"
#include "utilities/GeoCoordinate.h"
#include "utilities/CustomString.h"

class DispatchController {
private:
    LinkedList<Vehicle*> m_fleet;

public:
    DispatchController();
    ~DispatchController();

    void addVehicle(Vehicle* v);
    bool removeVehicle(int vehicleId);

    Vehicle* findNearestVehicle(const GeoCoordinate& location) const;

    Vehicle* dispatchToRoute(int routeId, const GeoCoordinate& location);

    int getAvailableVehicleCount() const;
};