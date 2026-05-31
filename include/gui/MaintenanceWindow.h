#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QDateEdit>
#include <QComboBox>
#include <QLabel>

class MaintenanceWindow : public QWidget
{
    Q_OBJECT

private:
    QTableWidget* m_table;

    QComboBox* m_vehicleBox;
    QComboBox* m_typeBox;
    QDateEdit* m_dateEdit;

    QPushButton* m_scheduleBtn;
    QLabel* m_statusLabel;

    void setupUI();
    void loadMaintenanceJobs();

private slots:
    void scheduleMaintenance();

public:
    explicit MaintenanceWindow(QWidget *parent = nullptr);
    ~MaintenanceWindow();
};