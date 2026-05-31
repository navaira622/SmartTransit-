#include "entities/SMSNotifier.h"
#include <string>

void SMSNotifier::sendNotification(const CustomString& msg, int priority) {
    CustomString logEntry = "SMS | P:";

    logEntry += CustomString(std::to_string(priority).c_str());
    logEntry += " | ";
    logEntry += msg;

    m_log.append(logEntry);
}