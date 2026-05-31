#include "entities/SurgeRideHail.h"

double SurgeRideHail::calculateFare(double distanceKm, int passengerCount, bool isPeakHour) const {
    double baseFare = distanceKm * 3.0;

    double surge = 1.0;

    if (isPeakHour) {
        surge += 0.5; // 50% surge
    }

    if (passengerCount > 1) {
        surge += 0.1 * passengerCount; // group multiplier
    }

    return baseFare * surge;
}

double SurgeRideHail::applyDiscount(double baseFare, int loyaltyPoints) const {
    double discount = (loyaltyPoints / 300.0) * 0.08 * baseFare;
    return baseFare - discount;
}

CustomString SurgeRideHail::getFareType() const {
    return "SurgeRideHail";
}

double SurgeRideHail::getMinimumFare() const {
    return 25.0;
}

CustomString SurgeRideHail::generateReceipt(double fare, const CustomString& tripId) const {
    std::string text = "RideHail Trip " + std::string(tripId.c_str()) +
                       " Fare: " + std::to_string(fare);
    return CustomString(text.c_str());
}
