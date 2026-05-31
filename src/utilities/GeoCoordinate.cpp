#include "utilities/GeoCoordinate.h"
#include <cmath>
#include <cstdio>

// Fix for M_PI if missing
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GeoCoordinate::GeoCoordinate()
    : latitude(0.0), longitude(0.0) {}

GeoCoordinate::GeoCoordinate(double lat, double lon)
    : latitude(lat), longitude(lon) {}

GeoCoordinate::GeoCoordinate(const GeoCoordinate& other)
    : latitude(other.latitude), longitude(other.longitude) {}

double GeoCoordinate::getLatitude() const {
    return latitude;
}

double GeoCoordinate::getLongitude() const {
    return longitude;
}

void GeoCoordinate::setLatitude(double lat) {
    latitude = lat;
}

void GeoCoordinate::setLongitude(double lon) {
    longitude = lon;
}

bool GeoCoordinate::isValid() const {
    return (latitude >= -90.0 && latitude <= 90.0 &&
            longitude >= -180.0 && longitude <= 180.0);
}

double GeoCoordinate::distanceTo(const GeoCoordinate& other) const {
    double lat1 = latitude * M_PI / 180.0;
    double lon1 = longitude * M_PI / 180.0;
    double lat2 = other.latitude * M_PI / 180.0;
    double lon2 = other.longitude * M_PI / 180.0;

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) *
                   sin(dlon / 2) * sin(dlon / 2);

    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS_KM * c;
}

double GeoCoordinate::bearingTo(const GeoCoordinate& other) const {
    double lat1 = latitude * M_PI / 180.0;
    double lat2 = other.latitude * M_PI / 180.0;
    double dlon = (other.longitude - longitude) * M_PI / 180.0;

    double y = sin(dlon) * cos(lat2);
    double x = cos(lat1) * sin(lat2)
               - sin(lat1) * cos(lat2) * cos(dlon);

    double angle = atan2(y, x) * 180.0 / M_PI;

    if (angle < 0)
        angle += 360.0;

    return angle;
}

CustomString GeoCoordinate::toString() const {
    char buffer[80];
    std::snprintf(buffer, sizeof(buffer), "%.6f,%.6f", latitude, longitude);
    return CustomString(buffer);
}

bool GeoCoordinate::operator==(const GeoCoordinate& other) const {
    return (fabs(latitude - other.latitude) < EPSILON &&
            fabs(longitude - other.longitude) < EPSILON);
}

bool GeoCoordinate::operator!=(const GeoCoordinate& other) const {
    return !(*this == other);
}

double GeoCoordinate::operator-(const GeoCoordinate& other) const {
    return distanceTo(other);
}

std::ostream& operator<<(std::ostream& os, const GeoCoordinate& g) {
    os << g.latitude << "," << g.longitude;
    return os;
}

std::istream& operator>>(std::istream& is, GeoCoordinate& g) {
    char comma;
    is >> g.latitude >> comma >> g.longitude;
    return is;
}