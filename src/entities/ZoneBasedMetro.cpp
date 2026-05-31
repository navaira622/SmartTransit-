#include "entities/ZoneBasedMetro.h"

double ZoneBasedMetro::calculateFare(double distanceKm, int passengerCount, bool isPeakHour) const {
    double fare = 20.0; // base zone entry fee

    int zones = static_cast<int>(distanceKm / 5) + 1;
    fare += zones * 5.0;

    if (isPeakHour) {
        fare *= 1.15;
    }

    return fare;
}

double ZoneBasedMetro::applyDiscount(double baseFare, int loyaltyPoints) const {
    double discount = (loyaltyPoints / 200.0) * 0.1 * baseFare;
    return baseFare - discount;
}

CustomString ZoneBasedMetro::getFareType() const {
    return "ZoneBasedMetro";
}

double ZoneBasedMetro::getMinimumFare() const {
    return 15.0;
}

CustomString ZoneBasedMetro::generateReceipt(double fare, const CustomString& tripId) const {
    std::string text = "Metro Trip " + std::string(tripId.c_str()) +
                       " Fare: " + std::to_string(fare);
    return CustomString(text.c_str());
}
