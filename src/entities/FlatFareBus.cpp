#include "entities/FlatFareBus.h"
#include <string>

double FlatFareBus::calculateFare(double distanceKm, int passengerCount, bool isPeakHour) const {
    double fare = distanceKm * 2.0;

    if (isPeakHour) {
        fare *= 1.2;
    }

    return fare;
}

double FlatFareBus::applyDiscount(double baseFare, int loyaltyPoints) const {
    double discount = (loyaltyPoints / 100.0) * 0.05 * baseFare;
    return baseFare - discount;
}

CustomString FlatFareBus::getFareType() const {
    return CustomString("FlatFareBus");
}

double FlatFareBus::getMinimumFare() const {
    return 10.0;
}

CustomString FlatFareBus::generateReceipt(double fare, const CustomString& tripId) const {
    std::string text = "Trip " + std::string(tripId.c_str()) +
                       " Fare: " + std::to_string(fare);
    return CustomString(text.c_str());
}
