#pragma once
#include "entities/IPaymentProcessor.h"
#include "utilities/CustomString.h"

class QRCodeProcessor : public IPaymentProcessor {
private:
    CustomString m_qrCode;
    bool m_isScanned;
    double m_lastAmount;

public:
    QRCodeProcessor();
    QRCodeProcessor(const CustomString& qrCode);

    bool processPayment(double amount) override;
    bool refund(const CustomString& transactionId) override;
    CustomString getPaymentMethod() const override;
    CustomString generateTransactionId() const override;
    bool validateDetails() const override;
};