#include "entities/Trip.h"

// ================= CONSTRUCTORS =================
Trip::Trip()
    : m_tripId(0),
    m_vehicleId(0),
    m_driverId(0),
    m_routeId(0),
    m_passengersBoardedTotal(0),
    m_status(TripStatus::SCHEDULED),
    m_delayMinutes(0)
{}

Trip::Trip(int tripId, int vehicleId, int driverId,
           int routeId, const CustomTime& startTime)
    : m_tripId(tripId),
    m_vehicleId(vehicleId),
    m_driverId(driverId),
    m_routeId(routeId),
    m_startTime(startTime),
    m_passengersBoardedTotal(0),
    m_status(TripStatus::SCHEDULED),
    m_delayMinutes(0)
{}

Trip::Trip(const Trip& other) = default;
Trip::~Trip() = default;

// ================= GETTERS =================
int        Trip::getTripId()               const { return m_tripId; }
int        Trip::getVehicleId()            const { return m_vehicleId; }
int        Trip::getDriverId()             const { return m_driverId; }
int        Trip::getRouteId()              const { return m_routeId; }
CustomTime Trip::getStartTime()            const { return m_startTime; }
CustomTime Trip::getActualStartTime()      const { return m_actualStartTime; }
CustomTime Trip::getEndTime()              const { return m_endTime; }
int        Trip::getPassengersBoardedTotal() const { return m_passengersBoardedTotal; }
TripStatus Trip::getStatus()               const { return m_status; }
int        Trip::getDelayMinutes()         const { return m_delayMinutes; }

// ================= SETTERS =================
void Trip::setActualStartTime(const CustomTime& t) { m_actualStartTime = t; }
void Trip::setEndTime(const CustomTime& t)         { m_endTime = t; }
void Trip::setStatus(TripStatus s)                 { m_status = s; }
void Trip::setDelayMinutes(int d)                  { m_delayMinutes = d; }
void Trip::addPassengers(int count)                { m_passengersBoardedTotal += count; }

// ================= SERIALIZATION =================
// Binary fields first, then three time strings on a line.
// deserialize() must read in exactly the same order.
void Trip::serialize(std::ofstream& out) const
{
    out.write((const char*)&m_tripId,                sizeof(m_tripId));
    out.write((const char*)&m_vehicleId,             sizeof(m_vehicleId));
    out.write((const char*)&m_driverId,              sizeof(m_driverId));
    out.write((const char*)&m_routeId,               sizeof(m_routeId));
    out.write((const char*)&m_passengersBoardedTotal, sizeof(m_passengersBoardedTotal));
    out.write((const char*)&m_delayMinutes,          sizeof(m_delayMinutes));

    int status = (int)m_status;
    out.write((const char*)&status, sizeof(status));

    // Time fields: stored as "HH:MM:SS" strings separated by spaces
    // toString24h() returns a std::string via CustomTime
    std::string st = m_startTime.toString24h();
    std::string at = m_actualStartTime.toString24h();
    std::string et = m_endTime.toString24h();
    out << st << " " << at << " " << et << "\n";
}

// ================= DESERIALIZATION =================
// Fixed: original code had "[in.read](http://in.read)" — markdown link
// corruption from copy-paste. Replaced with plain in.read() calls.
void Trip::deserialize(std::ifstream& in)
{
    in.read((char*)&m_tripId,                sizeof(m_tripId));
    in.read((char*)&m_vehicleId,             sizeof(m_vehicleId));
    in.read((char*)&m_driverId,              sizeof(m_driverId));
    in.read((char*)&m_routeId,               sizeof(m_routeId));
    in.read((char*)&m_passengersBoardedTotal, sizeof(m_passengersBoardedTotal));
    in.read((char*)&m_delayMinutes,          sizeof(m_delayMinutes));

    int status = 0;
    in.read((char*)&status, sizeof(status));
    m_status = (TripStatus)status;

    // Read the three time strings written by serialize()
    std::string st, at, et;
    in >> st >> at >> et;

    m_startTime        = CustomTime::fromString(st);
    m_actualStartTime  = CustomTime::fromString(at);
    m_endTime          = CustomTime::fromString(et);

    // Consume the trailing newline so the next record starts cleanly
    in.ignore();
}

// ================= STREAM OPERATOR =================
std::ostream& operator<<(std::ostream& os, const Trip& trip)
{
    os << "Trip ID: "  << trip.m_tripId
       << " Vehicle: " << trip.m_vehicleId
       << " Route: "   << trip.m_routeId
       << " Status: "  << (int)trip.m_status;
    return os;
}