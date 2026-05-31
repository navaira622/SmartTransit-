#include "entities/AdminUser.h"
#include <string>

void AdminUser::sendNotification(const CustomString& msg, int priority) {
    CustomString log = "ADMIN NOTIF | P:";
    log += CustomString(std::to_string(priority).c_str());
    log += " | ";
    log += msg;

    m_notificationLog.append(log);
}

CustomString AdminUser::getDeliveryLog() const {
    CustomString result;

    for (int i = 0; i < m_notificationLog.size(); i++) {
        result += m_notificationLog[i];
        result += "\n";
    }

    return result;
}

void AdminUser::clearLog() {
    m_notificationLog.clear();
}