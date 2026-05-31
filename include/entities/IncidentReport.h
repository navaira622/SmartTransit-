#pragma once

#include <fstream>
#include "entities/Incident.h"
#include "datastructs/DynamicArray.h"

class IncidentReport {
private:
    DynamicArray<Incident*> m_incidents;

public:
    IncidentReport();
    ~IncidentReport();

    void addIncident(Incident* incident);
    void removeIncident(int index);

    DynamicArray<Incident*> getIncidents() const;

    void serialize(std::ofstream& out) const;
    void deserialize(std::ifstream& in);
};