#include "controllers/FleetController.h"
#include "controllers/FileController.h"
#include "controllers/AuthController.h"
#include "exceptions/UnauthorisedAccessException.h"

// ================= STATIC =================
FleetController* FleetController::instance = nullptr;

// ================= CONSTRUCTOR =================
FleetController::FleetController() {}

// ================= DESTRUCTOR =================
FleetController::~FleetController() {
    clearFleet();
}

// ================= SINGLETON =================
FleetController& FleetController::getInstance() {
    if (!instance)
        instance = new FleetController();

    return *instance;
}

// ================= ADD VEHICLE =================
void FleetController::addVehicle(Vehicle* v) {
    if (!AuthController::getInstance().isAdmin()) {
        throw UnauthorisedAccessException(
            "Only admin can add vehicles",
            "FleetController",
            403
            );
    }

    m_vehicles.append(v);
    saveFleet();
}

void FleetController::addVehicleSystem(Vehicle* v) {
    if (!v) return;
    m_vehicles.append(v);
    FileController::getInstance().logAction(
        "Vehicle added by system seed",
        "SYSTEM"
        );
}
// ================= REMOVE VEHICLE =================
bool FleetController::removeVehicle(int vehicleId) {
    for (int i = 0; i < m_vehicles.size(); i++) {
        Vehicle* v = m_vehicles[i];

        if (v && v->getId() == vehicleId) {
            delete v;
            m_vehicles.remove(i);

            FileController::getInstance().logAction(
                "Vehicle removed",
                "SYSTEM"
                );

            return true;
        }
    }

    return false;
}

// ================= FIND BY ID =================
Vehicle* FleetController::findVehicleById(int vehicleId) const {
    for (int i = 0; i < m_vehicles.size(); i++) {
        Vehicle* v = m_vehicles[i];

        if (v && v->getId() == vehicleId)
            return v;
    }
    return nullptr;
}

// ================= FIND BY REGISTRATION =================
Vehicle* FleetController::findVehicleByRegistration(const CustomString& regNo) const {
    for (int i = 0; i < m_vehicles.size(); i++) {
        Vehicle* v = m_vehicles[i];

        if (v && v->getRegistrationNo() == regNo)
            return v;
    }
    return nullptr;
}

// ================= TOTAL VEHICLES =================
int FleetController::getTotalVehicles() const {
    return m_vehicles.size();
}

// ================= GET ALL VEHICLES =================
DynamicArray<Vehicle*> FleetController::getAllVehicles() const {
    return m_vehicles;
}

// ================= CLEAR FLEET =================
void FleetController::clearFleet() {
    for (int i = 0; i < m_vehicles.size(); i++) {
        delete m_vehicles[i];
    }

    m_vehicles.clear();

    FileController::getInstance().logAction(
        "Fleet cleared",
        "SYSTEM"
        );
}

// ================= PERSISTENCE =================
void FleetController::saveFleet() {
    FileController::getInstance().saveAllVehicles(m_vehicles);

    FileController::getInstance().logAction(
        "Fleet saved",
        "SYSTEM"
        );
}

void FleetController::loadFleet() {
    FileController::getInstance().loadAllVehicles(m_vehicles);

    FileController::getInstance().logAction(
        "Fleet loaded",
        "SYSTEM"
        );
}