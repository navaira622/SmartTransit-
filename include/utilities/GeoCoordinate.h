 #pragma once

#include <iostream>
#include "utilities/CustomString.h"

class GeoCoordinate {
private:
    double latitude;
    double longitude;

    static constexpr double EARTH_RADIUS_KM = 6371.0;
    static constexpr double EPSILON = 1e-6;

public:
    GeoCoordinate();
    GeoCoordinate(double lat, double lon);
    GeoCoordinate(const GeoCoordinate& other);

    // Getters
    double getLatitude() const;
    double getLongitude() const;

    // Setters
    void setLatitude(double lat);
    void setLongitude(double lon);

    // Utility
    bool isValid() const;
    double distanceTo(const GeoCoordinate& other) const;
    double bearingTo(const GeoCoordinate& other) const;

    CustomString toString() const;

    // Operators
    bool operator==(const GeoCoordinate& other) const;
    bool operator!=(const GeoCoordinate& other) const;
    double operator-(const GeoCoordinate& other) const;

    // Stream operators
    friend std::ostream& operator<<(std::ostream& os, const GeoCoordinate& g);
    friend std::istream& operator>>(std::istream& is, GeoCoordinate& g);
};