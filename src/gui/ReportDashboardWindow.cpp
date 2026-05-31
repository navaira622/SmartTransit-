#include "gui/ReportDashboardWindow.h"

// Controller (you should already have this)
#include "controllers/ReportController.h"

// Qt
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <stdexcept>

ReportDashboardWindow::ReportDashboardWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Report Dashboard");
    resize(700, 500);

    // ================= UI =================
    m_reportSelector = new QComboBox(this);
    m_fromDate = new QDateEdit(this);
    m_toDate = new QDateEdit(this);

    m_generateBtn = new QPushButton("Generate Report", this);
    m_exportBtn = new QPushButton("Export CSV", this);

    m_preview = new QTextBrowser(this);
    m_status = new QLabel("Ready", this);

    m_fromDate->setCalendarPopup(true);
    m_toDate->setCalendarPopup(true);

    m_reportSelector->addItems({
        "Fleet Summary",
        "Trip Analysis",
        "Revenue Report",
        "Maintenance Report"
    });

    // ================= Layout =================
    auto* layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("Select Report Type"));
    layout->addWidget(m_reportSelector);

    layout->addWidget(new QLabel("From Date"));
    layout->addWidget(m_fromDate);

    layout->addWidget(new QLabel("To Date"));
    layout->addWidget(m_toDate);

    auto* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(m_generateBtn);
    btnLayout->addWidget(m_exportBtn);

    layout->addLayout(btnLayout);
    layout->addWidget(m_preview);
    layout->addWidget(m_status);

    // ================= Signals =================
    connect(m_generateBtn, &QPushButton::clicked,
            this, &ReportDashboardWindow::generateReport);

    connect(m_exportBtn, &QPushButton::clicked,
            this, &ReportDashboardWindow::exportCSV);
}

ReportDashboardWindow::~ReportDashboardWindow()
{
}

// ================= GENERATE REPORT =================
void ReportDashboardWindow::generateReport()
{
    try
    {
        QString type = m_reportSelector->currentText();
        QDate from = m_fromDate->date();
        QDate to = m_toDate->date();

        if (from > to)
        {
            throw std::runtime_error("Invalid date range");
        }

        // Controller call (NO logic in UI)
        ReportController& rc = ReportController::getInstance();

        QString report = rc.generateReport(
            type.toStdString(),
            from.toString("yyyy-MM-dd").toStdString(),
            to.toString("yyyy-MM-dd").toStdString()
            );

        m_preview->setText(report);
        m_status->setText("Report generated successfully");
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Report Error", e.what());
        m_status->setText("Failed to generate report");
    }
}

// ================= EXPORT CSV =================
void ReportDashboardWindow::exportCSV()
{
    try
    {
        ReportController& rc = ReportController::getInstance();

        bool ok = rc.exportToCSV(m_preview->toPlainText().toStdString());

        if (!ok)
            throw std::runtime_error("Export failed");

        QString path = rc.getLastExportPath();
        m_status->setText("CSV exported: " + path);
        QMessageBox::information(this, "Success", "CSV file created automatically at:\n" + path);
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Export Error", e.what());
    }
}