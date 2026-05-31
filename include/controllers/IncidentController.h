#pragma once
#include "entities/IncidentReport.h"
#include "entities/Incident.h"
#include "entities/INotifiable.h"
#include "datastructs/LinkedList.h"
#include "utilities/CustomString.h"

class IncidentController {
private:
    LinkedList<IncidentReport*> m_incidents;
    LinkedList<INotifiable*> m_observers;

public:
    IncidentController();
    ~IncidentController();

    void logIncident(IncidentReport* incident);

    bool resolveIncident(int incidentId);
    bool escalateIncident(int incidentId, const CustomString& reason);

    Incident* findIncidentById(int incidentId) const;

    int getTotalIncidents() const;

    void registerObserver(INotifiable* observer);
    void notifyObservers(const CustomString& message);
};