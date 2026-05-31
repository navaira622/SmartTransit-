#include "entities/CorporateAccountProcessor.h"
#include <ctime>
#include <cstdio>

CorporateAccountProcessor::CorporateAccountProcessor()
    : m_companyName(""), m_creditLimit(0), m_usedCredit(0) {}

CorporateAccountProcessor::CorporateAccountProcessor(const CustomString& company, double limit)
    : m_companyName(company), m_creditLimit(limit), m_usedCredit(0) {}

bool CorporateAccountProcessor::processPayment(double amount) {
    if (!validateDetails()) return false;

    if (m_usedCredit + amount > m_creditLimit)
        return false;

    m_usedCredit += amount;
    return true;
}

bool CorporateAccountProcessor::refund(const CustomString& transactionId) {
    (void)transactionId;
    m_usedCredit = 0;
    return true;
}

CustomString CorporateAccountProcessor::getPaymentMethod() const {
    return "Corporate Account";
}

CustomString CorporateAccountProcessor::generateTransactionId() const {
    int id = rand() % 100000;
    char buffer[20];
    sprintf(buffer, "CORP-%d", id);
    return CustomString(buffer);
}

bool CorporateAccountProcessor::validateDetails() const {
    return !m_companyName.isEmpty() && m_creditLimit > 0;
}