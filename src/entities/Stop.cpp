#include "entities/Stop.h"

Stop::Stop()
    : m_stopId(0), m_stopName(""), m_position(), m_coveredShelter(false) {}

Stop::Stop(int id, const CustomString& name, const GeoCoordinate& pos, bool shelter)
    : m_stopId(id), m_stopName(name), m_position(pos), m_coveredShelter(shelter) {}

int Stop::getId() const {
    return m_stopId;
}

CustomString Stop::getStopName() const {
    return m_stopName;
}

GeoCoordinate Stop::getPosition() const {
    return m_position;
}

bool Stop::hasShelter() const {
    return m_coveredShelter;
}

void Stop::setStopId(int id) {
    m_stopId = id;
}

void Stop::setStopName(const CustomString& name) {
    m_stopName = name;
}

void Stop::setPosition(const GeoCoordinate& pos) {
    m_position = pos;
}

void Stop::setCoveredShelter(bool shelter) {
    m_coveredShelter = shelter;
}