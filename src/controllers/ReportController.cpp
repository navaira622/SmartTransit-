#include "controllers/ReportController.h"
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QString>
#include <QDebug>
#include <QDir>

ReportController* ReportController::instance = nullptr;

ReportController::ReportController() { qDebug() << "ReportController initialized"; }

ReportController& ReportController::getInstance()
{
    if (!instance) instance = new ReportController();
    return *instance;
}

QString ReportController::generateReport(const std::string& type,
                                         const std::string& from,
                                         const std::string& to)
{
    QString reportType = QString::fromStdString(type);
    QString generatedAt = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString body;
    if (reportType.contains("Revenue", Qt::CaseInsensitive)) {
        body = "Ticket revenue: 125000 PKR\nRide-hail revenue: 42000 PKR\nFreight revenue: 79000 PKR\nRefunds processed: 4\n";
    } else if (reportType.contains("Emission", Qt::CaseInsensitive)) {
        body = "CityBus CO2 estimate: 90 kg\nMetroTrain direct emissions: 0 kg\nFreightTruck CO2 estimate: 350 kg\n";
    } else if (reportType.contains("Incident", Qt::CaseInsensitive)) {
        body = "Open incidents: 2\nResolved incidents: 11\nCritical escalations: 1\n";
    } else {
        body = "Total vehicles: 5\nScheduled trips: 12\nActive routes: 3\nFleet utilisation: 62%\nMaintenance jobs due: 1\n";
    }
    return "Report Type: " + reportType + "\n" +
           "From: " + QString::fromStdString(from) + "\n" +
           "To: " + QString::fromStdString(to) + "\n" +
           "Generated: " + generatedAt + "\n\n" + body;
}

bool ReportController::exportToCSV(const std::string& data)
{
    QDir base(QDir::currentPath());
    if (!base.exists("reports") && !base.mkpath("reports")) {
        return false;
    }

    const QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    m_lastExportPath = base.filePath("reports/report_export_" + timestamp + ".csv");

    QFile file(m_lastExportPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    out << "Field,Value\n";
    for (const QString& line : QString::fromStdString(data).split('\n')) {
        if (line.trimmed().isEmpty()) continue;
        QString safe = line.trimmed();
        safe.replace('"', "'");
        QString field = safe;
        QString value = "";
        int colon = safe.indexOf(':');
        if (colon >= 0) {
            field = safe.left(colon).trimmed();
            value = safe.mid(colon + 1).trimmed();
        }
        out << '"' << field << "\",\"" << value << "\"\n";
    }
    file.close();
    return true;
}

QString ReportController::getLastExportPath() const
{
    return m_lastExportPath;
}
