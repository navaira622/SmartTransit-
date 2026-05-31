#include "entities/IncidentReport.h"

// Constructor
IncidentReport::IncidentReport() {
}

// Destructor
IncidentReport::~IncidentReport() {
    for (int i = 0; i < m_incidents.size(); i++) {
        delete m_incidents[i];
    }
    m_incidents.clear();
}

// Add incident
void IncidentReport::addIncident(Incident* incident) {
    m_incidents.append(incident);
}

// Remove incident
void IncidentReport::removeIncident(int index) {
    delete m_incidents[index];
    m_incidents.remove(index);
}

// Get incidents
DynamicArray<Incident*> IncidentReport::getIncidents() const {
    return m_incidents;
}

// Serialize
void IncidentReport::serialize(std::ofstream& out) const {
    out << m_incidents.size() << "\n";

    for (int i = 0; i < m_incidents.size(); i++) {
        m_incidents[i]->serialize(out);
    }
}

// Deserialize
void IncidentReport::deserialize(std::ifstream& in) {
    int count;
    in >> count;

    for (int i = 0; i < count; i++) {
        Incident* inc = new Incident(0);
        inc->deserialize(in);
        m_incidents.append(inc);
    }
}