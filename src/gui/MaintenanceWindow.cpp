#include "gui/MaintenanceWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

MaintenanceWindow::MaintenanceWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Maintenance Module");
    resize(700, 500);

    setupUI();
    loadMaintenanceJobs();
}

MaintenanceWindow::~MaintenanceWindow() {}

void MaintenanceWindow::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    // Table
    m_table = new QTableWidget(this);
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels(
        {"Vehicle", "Type", "Date", "Status"}
        );

    // Inputs
    m_vehicleBox = new QComboBox(this);
    m_typeBox = new QComboBox(this);
    m_dateEdit = new QDateEdit(this);

    m_vehicleBox->addItems({"Bus-101", "Bus-102", "Van-201"});
    m_typeBox->addItems({"Engine Check", "Oil Change", "Tire Replacement"});

    m_dateEdit->setCalendarPopup(true);

    // Button
    m_scheduleBtn = new QPushButton("Schedule Maintenance", this);
    m_statusLabel = new QLabel("Ready", this);

    // Layout row
    auto* inputLayout = new QHBoxLayout();

    inputLayout->addWidget(m_vehicleBox);
    inputLayout->addWidget(m_typeBox);
    inputLayout->addWidget(m_dateEdit);
    inputLayout->addWidget(m_scheduleBtn);

    layout->addWidget(m_table);
    layout->addLayout(inputLayout);
    layout->addWidget(m_statusLabel);

    connect(m_scheduleBtn, &QPushButton::clicked,
            this, &MaintenanceWindow::scheduleMaintenance);
}

void MaintenanceWindow::loadMaintenanceJobs()
{
    m_table->setRowCount(2);

    m_table->setItem(0, 0, new QTableWidgetItem("Bus-101"));
    m_table->setItem(0, 1, new QTableWidgetItem("Engine Check"));
    m_table->setItem(0, 2, new QTableWidgetItem("2026-05-01"));
    m_table->setItem(0, 3, new QTableWidgetItem("Pending"));

    m_table->setItem(1, 0, new QTableWidgetItem("Van-201"));
    m_table->setItem(1, 1, new QTableWidgetItem("Oil Change"));
    m_table->setItem(1, 2, new QTableWidgetItem("2026-05-03"));
    m_table->setItem(1, 3, new QTableWidgetItem("Completed"));
}

void MaintenanceWindow::scheduleMaintenance()
{
    QString vehicle = m_vehicleBox->currentText();
    QString type = m_typeBox->currentText();
    QString date = m_dateEdit->date().toString("yyyy-MM-dd");

    int row = m_table->rowCount();
    m_table->insertRow(row);

    m_table->setItem(row, 0, new QTableWidgetItem(vehicle));
    m_table->setItem(row, 1, new QTableWidgetItem(type));
    m_table->setItem(row, 2, new QTableWidgetItem(date));
    m_table->setItem(row, 3, new QTableWidgetItem("Scheduled"));

    m_statusLabel->setText("Maintenance scheduled successfully");

    QMessageBox::information(this,
                             "Success",
                             "Maintenance scheduled for " + vehicle);
}