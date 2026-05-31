#include "entities/PushNotifier.h"

void PushNotifier::sendNotification(const CustomString& msg, int priority) {
    CustomString logEntry = "PUSH | P:";
    logEntry += CustomString(std::to_string(priority).c_str());
    logEntry += " | ";
    logEntry += msg;

    m_log.append(logEntry);
}