#include "controllers/TripController.h"

// ================= STATIC =================
TripController* TripController::instance = nullptr;

// ================= CONSTRUCTOR / DESTRUCTOR =================
TripController::TripController() {}

TripController::~TripController() {
    clearTrips();
}

// ================= SINGLETON =================
TripController& TripController::getInstance() {
    if (!instance)
        instance = new TripController();
    return *instance;
}

// ================= CREATE =================
void TripController::createTrip(Trip* trip) {
    if (!trip) return;
    m_trips.append(trip);
    FileController::getInstance().logAction(
        CustomString("Trip created"), CustomString("SYSTEM"));
}

// ================= CANCEL =================
bool TripController::cancelTrip(int tripId) {
    Trip* t = findTripById(tripId);
    if (!t) return false;
    t->setStatus(TripStatus::CANCELLED);
    FileController::getInstance().logAction(
        CustomString("Trip cancelled"), CustomString("SYSTEM"));
    return true;
}

// ================= START =================
bool TripController::startTrip(int tripId) {
    Trip* t = findTripById(tripId);
    if (!t) return false;
    t->setStatus(TripStatus::IN_PROGRESS);
    FileController::getInstance().logAction(
        CustomString("Trip started"), CustomString("SYSTEM"));
    return true;
}

// ================= END =================
bool TripController::endTrip(int tripId) {
    Trip* t = findTripById(tripId);
    if (!t) return false;
    t->setStatus(TripStatus::COMPLETED);
    FileController::getInstance().logAction(
        CustomString("Trip ended"), CustomString("SYSTEM"));
    return true;
}

// ================= FIND BY ID =================
Trip* TripController::findTripById(int tripId) const {
    for (int i = 0; i < m_trips.size(); ++i) {
        if (m_trips[i] && m_trips[i]->getTripId() == tripId)
            return m_trips[i];
    }
    return nullptr;
}

// ================= GET ALL =================
DynamicArray<Trip*> TripController::getAllTrips() const {
    return m_trips;
}

// ================= COUNT =================
int TripController::getTotalTrips() const {
    return m_trips.size();
}

// ================= CLEAR =================
void TripController::clearTrips() {
    for (int i = 0; i < m_trips.size(); ++i)
        delete m_trips[i];
    m_trips.clear();
}

// ================= PERSISTENCE =================
void TripController::saveTrips() {
    FileController::getInstance().saveAllTrips(m_trips);
    FileController::getInstance().logAction(
        CustomString("All trips saved"), CustomString("SYSTEM"));
}

void TripController::loadTrips() {
    FileController::getInstance().loadAllTrips(m_trips);
    FileController::getInstance().logAction(
        CustomString("All trips loaded"), CustomString("SYSTEM"));
}