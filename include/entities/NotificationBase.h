#pragma once
#include "INotifiable.h"
#include "datastructs/LinkedList.h"

class NotificationBase : public INotifiable {
protected:
    LinkedList<CustomString> m_log;

public:
    CustomString getDeliveryLog() const override;
    void clearLog() override;
};