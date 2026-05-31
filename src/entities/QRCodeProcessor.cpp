#include "entities/QRCodeProcessor.h"
#include <cstdlib>
#include <ctime>
#include <cstdio>

QRCodeProcessor::QRCodeProcessor()
    : m_qrCode(""), m_isScanned(false), m_lastAmount(0.0) {}

QRCodeProcessor::QRCodeProcessor(const CustomString& qrCode)
    : m_qrCode(qrCode), m_isScanned(true), m_lastAmount(0.0) {}

bool QRCodeProcessor::processPayment(double amount) {
    if (!validateDetails() || amount <= 0)
        return false;

    m_lastAmount = amount;
    return true;
}

bool QRCodeProcessor::refund(const CustomString& transactionId) {
    if (transactionId.isEmpty())
        return false;

    m_lastAmount = 0.0;
    return true;
}

CustomString QRCodeProcessor::getPaymentMethod() const {
    return "QRCode Payment";
}

CustomString QRCodeProcessor::generateTransactionId() const {
    srand(time(0));
    int num = rand() % 10000;

    char buffer[20];
    sprintf(buffer, "QR-%d", num);

    return CustomString(buffer);
}

bool QRCodeProcessor::validateDetails() const {
    return !m_qrCode.isEmpty() && m_isScanned;
}