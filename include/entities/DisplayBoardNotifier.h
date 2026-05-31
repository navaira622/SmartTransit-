#pragma once
#include "NotificationBase.h"

class DisplayBoardNotifier : public NotificationBase {
public:
    void sendNotification(const CustomString& msg, int priority) override;
};