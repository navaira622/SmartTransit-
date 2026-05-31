#pragma once

#include "utilities/CustomString.h"
#include "datastructs/LinkedList.h"

class SMSNotifier {
private:
    LinkedList<CustomString> m_log;

public:
    void sendNotification(const CustomString& msg, int priority);
};