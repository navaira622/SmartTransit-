#include "entities/SeniorDriver.h"

SeniorDriver::SeniorDriver()
    : Driver(), m_menteeCount(0) {}

SeniorDriver::SeniorDriver(int mentees)
    : Driver(), m_menteeCount(mentees) {}

void SeniorDriver::addAward(const CustomString& award) {
    m_awardsList.append(award);
}

CustomString SeniorDriver::getEntityType() const {
    return "SeniorDriver";
}
//member function
double SeniorDriver::calculateMonthlySalary() const {
    double base = Driver::calculateMonthlySalary();
    return base + (m_menteeCount * 5000) + (m_awardsList.size() * 2000);
}