#pragma once
#include "entities/IPaymentProcessor.h"
#include "utilities/CustomString.h"

class CorporateAccountProcessor : public IPaymentProcessor {
private:
    CustomString m_companyName;
    double m_creditLimit;
    double m_usedCredit;

public:
    CorporateAccountProcessor();
    CorporateAccountProcessor(const CustomString& company, double limit);

    bool processPayment(double amount) override;
    bool refund(const CustomString& transactionId) override;
    CustomString getPaymentMethod() const override;
    CustomString generateTransactionId() const override;
    bool validateDetails() const override;
};