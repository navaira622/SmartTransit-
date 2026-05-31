#pragma once
#include "NotificationBase.h"

class EmailNotifier : public NotificationBase {
public:
    void sendNotification(const CustomString& msg, int priority) override;
};