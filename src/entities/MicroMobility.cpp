#include "entities/MicroMobility.h"

double MicroMobility::calculateFare(double distanceKm, int passengerCount, bool isPeakHour) const {
    double baseFare = 1.0; // very cheap base

    double perKm = 2.0;

    double fare = baseFare + (distanceKm * perKm);

    if (isPeakHour) {
        fare *= 1.1; // small surge only
    }

    return fare;
}

double MicroMobility::applyDiscount(double baseFare, int loyaltyPoints) const {
    double discount = (loyaltyPoints / 150.0) * 0.1 * baseFare;
    return baseFare - discount;
}

CustomString MicroMobility::getFareType() const {
    return "MicroMobility";
}

double MicroMobility::getMinimumFare() const {
    return 5.0;
}

CustomString MicroMobility::generateReceipt(double fare, const CustomString& tripId) const {
    std::string text = "Micro Trip " + std::string(tripId.c_str()) +
                       " Fare: " + std::to_string(fare);
    return CustomString(text.c_str());
}
