#include "entities/MaintenanceJob.h"

MaintenanceJob::MaintenanceJob()
    : m_jobId(0),
      m_vehicleId(0),
      m_technicianId(0),
      m_cost(0.0),
      m_status(JobStatus::PENDING)
{
}

MaintenanceJob::MaintenanceJob(int jobId,
                               int vehicleId,
                               int technicianId,
                               const CustomString& description,
                               const CustomDate& scheduledDate,
                               double cost,
                               JobStatus status)
    : m_jobId(jobId),
      m_vehicleId(vehicleId),
      m_technicianId(technicianId),
      m_description(description),
      m_scheduledDate(scheduledDate),
      m_cost(cost),
      m_status(status)
{
}

int MaintenanceJob::getJobId() const
{
    return m_jobId;
}

int MaintenanceJob::getVehicleId() const
{
    return m_vehicleId;
}

int MaintenanceJob::getTechnicianId() const
{
    return m_technicianId;
}

CustomString MaintenanceJob::getDescription() const
{
    return m_description;
}

CustomDate MaintenanceJob::getScheduledDate() const
{
    return m_scheduledDate;
}

CustomDate MaintenanceJob::getCompletedDate() const
{
    return m_completedDate;
}

double MaintenanceJob::getCost() const
{
    return m_cost;
}

JobStatus MaintenanceJob::getStatus() const
{
    return m_status;
}

void MaintenanceJob::setCompletedDate(const CustomDate& date)
{
    m_completedDate = date;
}

void MaintenanceJob::setStatus(JobStatus status)
{
    m_status = status;
}

void MaintenanceJob::addPart(const CustomString& part)
{
    m_parts.append(part);
}

std::ostream& operator<<(std::ostream& os, const MaintenanceJob& job)
{
    os << "Job ID: " << job.m_jobId
       << ", Vehicle ID: " << job.m_vehicleId
       << ", Cost: " << job.m_cost;
    return os;
}
