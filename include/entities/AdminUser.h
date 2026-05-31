#include "StaffMember.h"
#include "INotifiable.h"
#include "datastructs/LinkedList.h"

class AdminUser : public StaffMember, public INotifiable {
private:
    CustomString m_username;
    CustomString m_passwordHash;
    int m_accessLevel;
    LinkedList<CustomString> m_activityLog;

    LinkedList<CustomString> m_notificationLog;

public:
    void sendNotification(const CustomString& msg, int priority) override;
    CustomString getDeliveryLog() const override;
    void clearLog() override;
};