#include "controllers/PaymentController.h"

// Constructor
PaymentController::PaymentController()
    : m_totalRevenue(0.0) {}

// Destructor
PaymentController::~PaymentController() {
    for (int i = 0; i < m_processors.size(); i++) {
        delete m_processors[i];
    }
    m_processors.clear();
}

// Add payment processor
void PaymentController::addProcessor(IPaymentProcessor* processor) {
    if (processor) {
        m_processors.append(processor);
    }
}

// Process payment
bool PaymentController::processPayment(double amount, IPaymentProcessor* processor) {
    if (!processor)
        return false;

    if (!processor->validateDetails())
        return false;

    if (processor->processPayment(amount)) {
        m_totalRevenue += amount;
        return true;
    }
    return false;
}
// Refund payment
bool PaymentController::refundPayment(const CustomString& transactionId, IPaymentProcessor* processor) {
    if (!processor)
        return false;

    return processor->refund(transactionId);
}
// Get revenue
double PaymentController::getTotalRevenue() const {
    return m_totalRevenue;
}