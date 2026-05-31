#include "entities/LoyaltyPointsProcessor.h"
#include <ctime>
#include <cstdio>

LoyaltyPointsProcessor::LoyaltyPointsProcessor()
    : m_points(0) {}

LoyaltyPointsProcessor::LoyaltyPointsProcessor(int points)
    : m_points(points) {}

bool LoyaltyPointsProcessor::processPayment(double amount) {
    if (!validateDetails()) return false;

    if (m_points < amount)
        return false;

    m_points -= (int)amount;
    return true;
}

bool LoyaltyPointsProcessor::refund(const CustomString& transactionId) {
    (void)transactionId;
    m_points += 10; // simple refund bonus
    return true;
}

CustomString LoyaltyPointsProcessor::getPaymentMethod() const {
    return "Loyalty Points";
}

CustomString LoyaltyPointsProcessor::generateTransactionId() const {
    int id = rand() % 100000;
    char buffer[20];
    sprintf(buffer, "LOY-%d", id);
    return CustomString(buffer);
}

bool LoyaltyPointsProcessor::validateDetails() const {
    return m_points >= 0;
}