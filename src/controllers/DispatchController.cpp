#include "controllers/DispatchController.h"

// Constructor
DispatchController::DispatchController() {}

// Destructor
DispatchController::~DispatchController() {
    for (int i = 0; i < m_fleet.size(); i++) {
        delete m_fleet[i];
    }
    m_fleet.clear();
}
void DispatchController::addVehicle(Vehicle* v) {
    if (v) {
        m_fleet.append(v);
    }
}

bool DispatchController::removeVehicle(int vehicleId) {
    for (int i = 0; i < m_fleet.size(); i++) {
        Vehicle* v = m_fleet[i];

        if (v && v->getId() == vehicleId) {
            delete v;
            m_fleet.remove(i);
            return true;
        }
    }
    return false;
}

// Find closest vehicle using GeoCoordinate distance
Vehicle* DispatchController::findNearestVehicle(const GeoCoordinate& location) const {
    Vehicle* best = nullptr;
    double bestDist = 1e9;

    for (int i = 0; i < m_fleet.size(); i++) {
        Vehicle* v = m_fleet[i];

        if (v) {
            double dist = v->getCurrentPosition() - location;
            // uses GeoCoordinate::operator- (distance in km)

            if (dist < bestDist) {
                bestDist = dist;
                best = v;
            }
        }
    }

    return best;
}

// Dispatch logic (simple version aligned with spec)
Vehicle* DispatchController::dispatchToRoute(int /*routeId*/, const GeoCoordinate& location) {
    Vehicle* v = findNearestVehicle(location);

    if (v) {
        return v;
    }

    return nullptr;
}

int DispatchController::getAvailableVehicleCount() const {
    return m_fleet.size();
}