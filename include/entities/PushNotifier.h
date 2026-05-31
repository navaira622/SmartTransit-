#pragma once
#include "NotificationBase.h"

class PushNotifier : public NotificationBase {
public:
    void sendNotification(const CustomString& msg, int priority) override;
};