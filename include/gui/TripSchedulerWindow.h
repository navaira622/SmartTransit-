// TripSchedulerWindow.h
#pragma once
#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include <QDateTimeEdit>
#include <QSpinBox>
#include <QString>

class TripSchedulerWindow : public QWidget
{
    Q_OBJECT

public:
    explicit TripSchedulerWindow(QWidget* parent = nullptr);
    explicit TripSchedulerWindow(const QString& role, QWidget* parent = nullptr);

private slots:
    void onCreateTrip();
    void onStartTrip();
    void onEndTrip();
    void onCancelTrip();
    void refreshTripTable();

private:
    void setupUI();
    void populateSelectors();

    QComboBox*     m_vehicleSelector;
    QSpinBox*      m_driverIdSpin;   // simple ID input; no StaffController dependency
    QComboBox*     m_routeSelector;
    QDateTimeEdit* m_startTimeEdit;
    QPushButton*   m_createBtn;
    QPushButton*   m_startBtn;
    QPushButton*   m_endBtn;
    QPushButton*   m_cancelBtn;

    QTableWidget*  m_tripTable;
    QLabel*        m_statusLabel;
    QString        m_role;
    bool           m_readOnlySchedule = false;
    void applyRoleMode();
};