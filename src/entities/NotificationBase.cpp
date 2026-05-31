#include "entities/NotificationBase.h"

CustomString NotificationBase::getDeliveryLog() const {
    CustomString result;

    for (int i = 0; i < m_log.size(); i++) {
        result += m_log[i];
        result += "\n";
    }

    return result;
}

void NotificationBase::clearLog() {
    m_log.clear();
}