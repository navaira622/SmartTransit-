#include "entities/EmailNotifier.h"

void EmailNotifier::sendNotification(const CustomString& msg, int priority) {
    CustomString logEntry = "EMAIL | P:";
    logEntry += CustomString(std::to_string(priority).c_str());
    logEntry += " | ";
    logEntry += msg;

    m_log.append(logEntry);
}