#pragma once

#include <string>
#include <QString>

class ReportController
{
private:
    static ReportController* instance;
    ReportController();
    QString m_lastExportPath;

public:
    static ReportController& getInstance();

    // required by GUI
    QString generateReport(const std::string& type,
                           const std::string& from,
                           const std::string& to);

    bool exportToCSV(const std::string& data);
    QString getLastExportPath() const;
};