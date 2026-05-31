#pragma once
#include "entities/IPaymentProcessor.h"
#include "utilities/CustomString.h"

class LoyaltyPointsProcessor : public IPaymentProcessor {
private:
    int m_points;

public:
    LoyaltyPointsProcessor();
    explicit LoyaltyPointsProcessor(int points);

    bool processPayment(double amount) override;
    bool refund(const CustomString& transactionId) override;
    CustomString getPaymentMethod() const override;
    CustomString generateTransactionId() const override;
    bool validateDetails() const override;
};