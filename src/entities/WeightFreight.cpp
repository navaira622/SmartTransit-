#include "entities/WeightFreight.h"

double WeightFreight::calculateFare(double distanceKm, int passengerCount, bool isPeakHour) const {
    // freight ignores passengers (cargo system)
    double baseRatePerKm = 5.0;

    double weightFactor = 1.0; 
    if (isPeakHour) {
        baseRatePerKm *= 1.1;
    }

    double fare = distanceKm * baseRatePerKm * weightFactor;

    return fare;
}

double WeightFreight::applyDiscount(double baseFare, int loyaltyPoints) const {
    // freight discounts are minimal (business logic)
    double discount = (loyaltyPoints / 500.0) * 0.03 * baseFare;
    return baseFare - discount;
}

CustomString WeightFreight::getFareType() const {
    return "WeightFreight";
}

double WeightFreight::getMinimumFare() const {
    return 50.0; // heavy logistics minimum cost
}

CustomString WeightFreight::generateReceipt(double fare, const CustomString& tripId) const {
    std::string text = "Freight Trip " + std::string(tripId.c_str()) +
                       " Cargo Fare: " + std::to_string(fare);
    return CustomString(text.c_str());
}
