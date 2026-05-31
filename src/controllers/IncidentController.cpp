#include "controllers/IncidentController.h"

// Constructor
IncidentController::IncidentController() {}

// Destructor
IncidentController::~IncidentController() {
    for (int i = 0; i < m_incidents.size(); i++) {
        delete m_incidents[i];
    }
    m_incidents.clear();
}

void IncidentController::logIncident(IncidentReport* incident) {
    if (!incident) return;

    m_incidents.append(incident);
    notifyObservers("Incident Logged");
}

bool IncidentController::resolveIncident(int incidentId) {
    for (int i = 0; i < m_incidents.size(); i++) {

        IncidentReport* report = m_incidents[i];
        if (!report) continue;

        DynamicArray<Incident*> incidents = report->getIncidents();

        for (int j = 0; j < incidents.size(); j++) {
            Incident* inc = incidents[j];

            if (inc && inc->getId() == incidentId) {
                inc->setResolved(true);
                notifyObservers("Incident Resolved");
                return true;
            }
        }
    }
    return false;
}

bool IncidentController::escalateIncident(int incidentId, const CustomString& reason) {
    for (int i = 0; i < m_incidents.size(); i++) {

        IncidentReport* report = m_incidents[i];
        if (!report) continue;

        DynamicArray<Incident*> incidents = report->getIncidents();

        for (int j = 0; j < incidents.size(); j++) {
            Incident* inc = incidents[j];

            if (inc && inc->getId() == incidentId) {
                inc->setEscalated(true);
                inc->setEscalationReason(reason);

                notifyObservers("Incident Escalated");
                return true;
            }
        }
    }
    return false;
}

Incident* IncidentController::findIncidentById(int incidentId) const {
    for (int i = 0; i < m_incidents.size(); i++) {

        IncidentReport* report = m_incidents[i];
        if (!report) continue;

        DynamicArray<Incident*> incidents = report->getIncidents();

        for (int j = 0; j < incidents.size(); j++) {
            Incident* inc = incidents[j];

            if (inc && inc->getId() == incidentId) {
                return inc;
            }
        }
    }
    return nullptr;
}

int IncidentController::getTotalIncidents() const {
    return m_incidents.size();
}

void IncidentController::registerObserver(INotifiable* observer) {
    if (observer)
        m_observers.append(observer);
}

void IncidentController::notifyObservers(const CustomString& message) {
    for (int i = 0; i < m_observers.size(); i++) {
        if (m_observers[i]) {
            m_observers[i]->sendNotification(message, 1);
        }
    }
}