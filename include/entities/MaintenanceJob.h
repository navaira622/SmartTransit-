#ifndef MAINTENANCEJOB_H
#define MAINTENANCEJOB_H

#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"
#include "datastructs/DynamicArray.h"
#include <iostream>

enum class JobStatus {
    PENDING,
    IN_PROGRESS,
    COMPLETED
};

class MaintenanceJob
{
private:
    int m_jobId;
    int m_vehicleId;
    int m_technicianId;
    CustomString m_description;
    CustomDate m_scheduledDate;
    CustomDate m_completedDate;
    DynamicArray<CustomString> m_parts;
    double m_cost;
    JobStatus m_status;

public:
    MaintenanceJob();

    MaintenanceJob(int jobId,
                   int vehicleId,
                   int technicianId,
                   const CustomString& description,
                   const CustomDate& scheduledDate,
                   double cost,
                   JobStatus status);

    int getJobId() const;
    int getVehicleId() const;
    int getTechnicianId() const;
    CustomString getDescription() const;
    CustomDate getScheduledDate() const;
    CustomDate getCompletedDate() const;
    double getCost() const;
    JobStatus getStatus() const;

    void setCompletedDate(const CustomDate& date);
    void setStatus(JobStatus status);
    void addPart(const CustomString& part);

    friend std::ostream& operator<<(std::ostream& os, const MaintenanceJob& job);
};

#endif