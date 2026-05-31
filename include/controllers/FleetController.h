#pragma once

#include "datastructs/DynamicArray.h"
#include "utilities/CustomString.h"
#include "entities/Vehicle.h"

class FleetController {
private:
    static FleetController* instance;
    DynamicArray<Vehicle*> m_vehicles;

    FleetController();

public:
    static FleetController& getInstance();
    ~FleetController();

    // ================= CRUD =================
    void addVehicle(Vehicle* vehicle);
    void addVehicleSystem(Vehicle* vehicle);
    bool removeVehicle(int vehicleId);

    Vehicle* findVehicleById(int vehicleId) const;
    Vehicle* findVehicleByRegistration(const CustomString& regNo) const;

    // ================= DATA =================
    int getTotalVehicles() const;
    DynamicArray<Vehicle*> getAllVehicles() const;

    // ================= MAINTENANCE =================
    void clearFleet();

    // ================= PERSISTENCE =================
    void saveFleet();
    void loadFleet();
};