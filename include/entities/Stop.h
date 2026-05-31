#pragma once

#include "utilities/CustomString.h"
#include "utilities/GeoCoordinate.h"

class Stop {
private:
    int m_stopId;
    CustomString m_stopName;
    GeoCoordinate m_position;
    bool m_coveredShelter;

public:
    Stop();
    Stop(int id, const CustomString& name, const GeoCoordinate& pos, bool shelter = false);
    int getId() const;
    CustomString getStopName() const;
    GeoCoordinate getPosition() const;
    bool hasShelter() const;

    // setters
    void setStopId(int id);
    void setStopName(const CustomString& name);
    void setPosition(const GeoCoordinate& pos);
    void setCoveredShelter(bool shelter);
};