#include "entities/Route.h"
#include "utilities/GeoCoordinate.h"

// ================= CONSTRUCTORS =================

Route::Route()
    : m_routeId(0),
    m_routeName(""),
    m_totalDistanceKm(0.0),
    m_frequencyMinutes(0),
    m_isActive(true) {}

Route::Route(int id, const CustomString& name)
    : m_routeId(id),
    m_routeName(name),
    m_totalDistanceKm(0.0),
    m_frequencyMinutes(0),
    m_isActive(true) {}

Route::Route(const Route& other)
    : m_routeId(other.m_routeId),
    m_routeName(other.m_routeName),
    m_totalDistanceKm(other.m_totalDistanceKm),
    m_frequencyMinutes(other.m_frequencyMinutes),
    m_isActive(other.m_isActive),
    m_stops(other.m_stops) {}

Route::~Route() {
    m_stops.clear();
}

// ================= GETTERS =================

int Route::getRouteId() const { return m_routeId; }
int Route::getId() const { return m_routeId; }
CustomString Route::getRouteName() const { return m_routeName; }

LinkedList<Stop*> Route::getStops() const { return m_stops; }

double Route::getTotalDistanceKm() const { return m_totalDistanceKm; }

int Route::getTotalStops() const { return m_stops.size(); }

int Route::getFrequencyMinutes() const { return m_frequencyMinutes; }

bool Route::isActive() const { return m_isActive; }

// ================= SETTERS =================

void Route::setRouteId(int id) { m_routeId = id; }

void Route::setRouteName(const CustomString& name) { m_routeName = name; }

void Route::setFrequency(int minutes) { m_frequencyMinutes = minutes; }

void Route::setActive(bool active) { m_isActive = active; }

// ================= STOP MANAGEMENT =================

void Route::addStop(Stop* stop) {
    if (stop) {
        m_stops.append(stop);
        recalculateDistance();
    }
}

bool Route::removeStop(int stopId) {
    for (int i = 0; i < m_stops.size(); i++) {
        Stop* s = m_stops[i];

        if (s && s->getId() == stopId) {
            m_stops.remove(i);
            recalculateDistance();
            return true;
        }
    }
    return false;
}

Stop* Route::findStop(int stopId) const {
    for (int i = 0; i < m_stops.size(); i++) {
        Stop* s = m_stops[i];

        if (s && s->getId() == stopId)
            return s;
    }
    return nullptr;
}

// ================= DISTANCE =================

void Route::recalculateDistance() {
    m_totalDistanceKm = 0.0;

    for (int i = 0; i < m_stops.size() - 1; i++) {
        Stop* a = m_stops[i];
        Stop* b = m_stops[i + 1];

        if (a && b) {
            m_totalDistanceKm += a->getPosition().distanceTo(b->getPosition());
        }
    }
}

// ================= SERIALIZATION (MODULE 8 FIXED) =================

void Route::serialize(std::ofstream& out) const {
    out.write((char*)&m_routeId, sizeof(m_routeId));
    out.write((char*)&m_frequencyMinutes, sizeof(m_frequencyMinutes));
    out.write((char*)&m_totalDistanceKm, sizeof(m_totalDistanceKm));
    out.write((char*)&m_isActive, sizeof(m_isActive));

    int len = m_routeName.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_routeName.c_str(), len);

    int count = m_stops.size();
    out.write((char*)&count, sizeof(count));

    for (int i = 0; i < count; i++) {
        Stop* s = m_stops[i];
        int stopId = s ? s->getId() : 0;
        out.write((char*)&stopId, sizeof(stopId));

        CustomString stopName = s ? s->getStopName() : CustomString("");
        int stopNameLen = stopName.length();
        out.write((char*)&stopNameLen, sizeof(stopNameLen));
        out.write(stopName.c_str(), stopNameLen);

        double lat = s ? s->getPosition().getLatitude() : 0.0;
        double lon = s ? s->getPosition().getLongitude() : 0.0;
        bool shelter = s ? s->hasShelter() : false;
        out.write((char*)&lat, sizeof(lat));
        out.write((char*)&lon, sizeof(lon));
        out.write((char*)&shelter, sizeof(shelter));
    }
}

// ================= DESERIALIZATION =================

void Route::deserialize(std::ifstream& in) {
    in.read((char*)&m_routeId, sizeof(m_routeId));
    in.read((char*)&m_frequencyMinutes, sizeof(m_frequencyMinutes));
    in.read((char*)&m_totalDistanceKm, sizeof(m_totalDistanceKm));
    in.read((char*)&m_isActive, sizeof(m_isActive));

    int len;
    in.read((char*)&len, sizeof(len));

    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';

    m_routeName = CustomString(buffer);
    delete[] buffer;

    int count;
    in.read((char*)&count, sizeof(count));

    m_stops.clear();

    for (int i = 0; i < count; i++) {
        int stopId = 0;
        in.read((char*)&stopId, sizeof(stopId));

        int stopNameLen = 0;
        in.read((char*)&stopNameLen, sizeof(stopNameLen));

        if (!in.good() || stopNameLen < 0 || stopNameLen > 512) {
            // Backward compatibility for older route files that only stored stop IDs.
            m_stops.clear();
            return;
        }

        char* stopBuffer = new char[stopNameLen + 1];
        in.read(stopBuffer, stopNameLen);
        stopBuffer[stopNameLen] = '\0';

        double lat = 0.0;
        double lon = 0.0;
        bool shelter = false;
        in.read((char*)&lat, sizeof(lat));
        in.read((char*)&lon, sizeof(lon));
        in.read((char*)&shelter, sizeof(shelter));

        if (in.good()) {
            Stop* stop = new Stop(stopId, CustomString(stopBuffer), GeoCoordinate(lat, lon), shelter);
            m_stops.append(stop);
        }
        delete[] stopBuffer;
    }
    recalculateDistance();
}