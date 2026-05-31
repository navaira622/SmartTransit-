#include "entities/Dispatcher.h"

Dispatcher::Dispatcher()
    : m_activeDeployments(0), m_zoneId("")
{
}

Dispatcher::Dispatcher(const CustomString& firstName,
                       const CustomString& lastName,
                       const CustomString& zoneId)
    : m_activeDeployments(0), m_zoneId(zoneId)
{
    m_firstName = firstName;
    m_lastName = lastName;
}

void Dispatcher::assignDeployment()
{
    m_activeDeployments++;
}

void Dispatcher::completeDeployment()
{
    if (m_activeDeployments > 0)
        m_activeDeployments--;
}

CustomString Dispatcher::toString() const
{
    return "Dispatcher";
}

CustomString Dispatcher::getEntityType() const
{
    return "Dispatcher";
}

void Dispatcher::serialize(std::ofstream& out) const
{
}

void Dispatcher::deserialize(std::ifstream& in)
{
}
