#pragma once

#include "entities/IPaymentProcessor.h"
#include "datastructs/DynamicArray.h"
#include "utilities/CustomString.h"

class PaymentController {
private:
    DynamicArray<IPaymentProcessor*> m_processors;
    double m_totalRevenue;

public:
    PaymentController();
    ~PaymentController();

    void addProcessor(IPaymentProcessor* processor);

    bool processPayment(double amount, IPaymentProcessor* processor);
    bool refundPayment(const CustomString& transactionId, IPaymentProcessor* processor);

    double getTotalRevenue() const;
};