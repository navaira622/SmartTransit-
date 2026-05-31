#include "gui/TripSchedulerWindow.h"
#include "controllers/TripController.h"
#include "controllers/FleetController.h"
#include "controllers/RouteController.h"
#include "entities/Trip.h"
#include "entities/Vehicle.h"
#include "entities/Route.h"
#include "utilities/CustomTime.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QDateTime>

TripSchedulerWindow::TripSchedulerWindow(QWidget* parent)
    : QWidget(parent), m_role("Admin")
{
    setupUI();
    applyRoleMode();
    refreshTripTable();
}

TripSchedulerWindow::TripSchedulerWindow(const QString& role, QWidget* parent)
    : QWidget(parent), m_role(role)
{
    setupUI();
    applyRoleMode();
    refreshTripTable();
}

void TripSchedulerWindow::setupUI()
{
    QVBoxLayout* main = new QVBoxLayout(this);

    // ── Schedule form ────────────────────────────────────────
    QGroupBox*   formBox = new QGroupBox("Schedule New Trip", this);
    QFormLayout* form    = new QFormLayout(formBox);

    m_vehicleSelector = new QComboBox(this);
    m_driverIdSpin    = new QSpinBox(this);
    m_driverIdSpin->setRange(1, 9999);
    m_driverIdSpin->setPrefix("Driver ID: ");
    m_routeSelector   = new QComboBox(this);
    m_startTimeEdit   = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    m_startTimeEdit->setCalendarPopup(true);
    m_startTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");

    populateSelectors();

    form->addRow("Vehicle:",    m_vehicleSelector);
    form->addRow("Driver:",     m_driverIdSpin);
    form->addRow("Route:",      m_routeSelector);
    form->addRow("Start Time:", m_startTimeEdit);

    m_createBtn = new QPushButton("Schedule Trip", this);
    form->addRow(m_createBtn);

    m_startBtn = new QPushButton("Start Trip", this);
    m_endBtn = new QPushButton("End Trip", this);
    m_cancelBtn = new QPushButton("Cancel Selected Trip", this);
    QHBoxLayout* actionButtons = new QHBoxLayout();
    actionButtons->addWidget(m_startBtn);
    actionButtons->addWidget(m_endBtn);
    actionButtons->addWidget(m_cancelBtn);

    // ── Trip list table ──────────────────────────────────────
    m_tripTable = new QTableWidget(this);
    m_tripTable->setColumnCount(6);
    m_tripTable->setHorizontalHeaderLabels({
        "Trip ID", "Vehicle ID", "Driver ID",
        "Route ID", "Start Time", "Status"
    });
    m_tripTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);
    m_tripTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tripTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    m_statusLabel = new QLabel("", this);

    main->addWidget(formBox);
    main->addLayout(actionButtons);
    main->addWidget(m_tripTable, 1);
    main->addWidget(m_statusLabel);

    connect(m_createBtn, &QPushButton::clicked,
            this, &TripSchedulerWindow::onCreateTrip);
    connect(m_startBtn, &QPushButton::clicked,
            this, &TripSchedulerWindow::onStartTrip);
    connect(m_endBtn, &QPushButton::clicked,
            this, &TripSchedulerWindow::onEndTrip);
    connect(m_cancelBtn, &QPushButton::clicked,
            this, &TripSchedulerWindow::onCancelTrip);
}

void TripSchedulerWindow::applyRoleMode()
{
    if (m_role == "Driver") {
        m_readOnlySchedule = true;
        if (m_createBtn) m_createBtn->setVisible(false);
        if (m_vehicleSelector) m_vehicleSelector->setEnabled(false);
        if (m_driverIdSpin) m_driverIdSpin->setEnabled(false);
        if (m_routeSelector) m_routeSelector->setEnabled(false);
        if (m_startTimeEdit) m_startTimeEdit->setEnabled(false);
        m_statusLabel->setText("Driver mode: TripSchedulerWindow is read-only except Start Trip and End Trip. Scheduling, editing, and cancelling are blocked.");
        if (m_cancelBtn) m_cancelBtn->setVisible(false);
    } else if (m_role == "Dispatcher") {
        m_readOnlySchedule = true;
        if (m_createBtn) m_createBtn->setVisible(false);
        if (m_vehicleSelector) m_vehicleSelector->setEnabled(false);
        if (m_driverIdSpin) m_driverIdSpin->setEnabled(false);
        if (m_routeSelector) m_routeSelector->setEnabled(false);
        if (m_startTimeEdit) m_startTimeEdit->setEnabled(false);
        m_statusLabel->setText("Dispatcher mode: trip monitor only. Use Dispatch Console for assignment and emergency handling.");
    } else {
        m_readOnlySchedule = false;
        m_statusLabel->setText("Admin mode: schedule, start, end, or cancel trips.");
    }
}

void TripSchedulerWindow::populateSelectors()
{
    int oldVehicle = m_vehicleSelector->currentData().toInt();
    int oldRoute = m_routeSelector->currentData().toInt();

    m_vehicleSelector->clear();
    DynamicArray<Vehicle*> vs = FleetController::getInstance().getAllVehicles();
    if (vs.size() == 0) {
        m_vehicleSelector->addItem("-- add vehicles in Fleet first --", -1);
    }
    for (int i = 0; i < vs.size(); ++i) {
        if (!vs[i]) continue;
        QString label = QString::fromUtf8(vs[i]->getRegistrationNo().c_str())
            + "  (" + QString::fromUtf8(vs[i]->getVehicleCategory().c_str()) + ")";
        m_vehicleSelector->addItem(label, vs[i]->getId());
        if (vs[i]->getId() == oldVehicle)
            m_vehicleSelector->setCurrentIndex(m_vehicleSelector->count() - 1);
    }

    m_routeSelector->clear();
    DynamicArray<Route*> routes = RouteController::getInstance().getAllRoutes();
    if (routes.size() == 0) {
        m_routeSelector->addItem("-- no routes loaded --", -1);
    }
    for (int i = 0; i < routes.size(); ++i) {
        if (!routes[i]) continue;
        QString label = QString("%1 - %2")
            .arg(routes[i]->getId())
            .arg(QString::fromUtf8(routes[i]->getRouteName().c_str()));
        m_routeSelector->addItem(label, routes[i]->getId());
        if (routes[i]->getId() == oldRoute)
            m_routeSelector->setCurrentIndex(m_routeSelector->count() - 1);
    }
}

void TripSchedulerWindow::onCreateTrip()
{
    if (m_readOnlySchedule) { QMessageBox::warning(this, "Permission", "This role cannot schedule new trips."); return; }
    populateSelectors();
    // Guard: no real vehicle selected
    int vehicleId = m_vehicleSelector->currentData().toInt();
    if (vehicleId <= 0) {
        QMessageBox::warning(this, "Incomplete",
                             "Please add vehicles in Fleet Management before scheduling a trip.");
        return;
    }

    int routeId  = m_routeSelector->currentData().toInt();
    if (routeId <= 0) {
        QMessageBox::warning(this, "Incomplete",
                             "Please load routes before scheduling a trip.");
        return;
    }

    int driverId = m_driverIdSpin->value();

    // Build start time from the date-time picker
    QDateTime dt = m_startTimeEdit->dateTime();
    CustomTime ct(dt.time().hour(),
                  dt.time().minute(),
                  dt.time().second());

    // Use the parameterised constructor — Trip has no individual setters
    // for vehicleId/driverId/routeId (only getters exist per Trip.h)
    int nextTripId = 1;
    DynamicArray<Trip*> existingTrips = TripController::getInstance().getAllTrips();
    for (int i = 0; i < existingTrips.size(); ++i) {
        if (existingTrips[i] && existingTrips[i]->getTripId() >= nextTripId)
            nextTripId = existingTrips[i]->getTripId() + 1;
    }
    Trip* trip = new Trip(nextTripId, vehicleId, driverId, routeId, ct);

    try {
        TripController::getInstance().createTrip(trip);
        TripController::getInstance().saveTrips();
        m_statusLabel->setText("Trip scheduled successfully.");
        refreshTripTable();
    } catch (const std::exception& e) {
        delete trip;
        QMessageBox::critical(this, "Trip Error", e.what());
        m_statusLabel->setText(QString("Error: %1").arg(e.what()));
    }
}


static int selectedTripIdFromTable(QTableWidget* table)
{
    int row = table->currentRow();
    if (row < 0 || !table->item(row, 0)) return -1;
    return table->item(row, 0)->text().toInt();
}

void TripSchedulerWindow::onStartTrip()
{
    int id = selectedTripIdFromTable(m_tripTable);
    if (id <= 0) { QMessageBox::warning(this, "Trip", "Select a scheduled trip first."); return; }
    if (TripController::getInstance().startTrip(id)) {
        TripController::getInstance().saveTrips();
        m_statusLabel->setText("Trip started and status changed to IN_PROGRESS.");
        refreshTripTable();
    }
}

void TripSchedulerWindow::onEndTrip()
{
    int id = selectedTripIdFromTable(m_tripTable);
    if (id <= 0) { QMessageBox::warning(this, "Trip", "Select an in-progress trip first."); return; }
    if (TripController::getInstance().endTrip(id)) {
        TripController::getInstance().saveTrips();
        m_statusLabel->setText("Trip completed.");
        refreshTripTable();
    }
}

void TripSchedulerWindow::onCancelTrip()
{
    if (m_role == "Driver") { QMessageBox::warning(this, "Permission", "Driver cannot cancel trips."); return; }
    int id = selectedTripIdFromTable(m_tripTable);
    if (id <= 0) { QMessageBox::warning(this, "Trip", "Select a trip first."); return; }
    if (TripController::getInstance().cancelTrip(id)) {
        TripController::getInstance().saveTrips();
        m_statusLabel->setText("Trip cancelled. Vehicle and driver are free again.");
        refreshTripTable();
    }
}

void TripSchedulerWindow::refreshTripTable()
{
    m_tripTable->setRowCount(0);

    DynamicArray<Trip*> trips =
        TripController::getInstance().getAllTrips();

    for (int i = 0; i < trips.size(); ++i) {
        Trip* t = trips[i];
        if (!t) continue;

        int row = m_tripTable->rowCount();
        m_tripTable->insertRow(row);

        m_tripTable->setItem(row, 0,
                             new QTableWidgetItem(QString::number(t->getTripId())));
        m_tripTable->setItem(row, 1,
                             new QTableWidgetItem(QString::number(t->getVehicleId())));
        m_tripTable->setItem(row, 2,
                             new QTableWidgetItem(QString::number(t->getDriverId())));
        m_tripTable->setItem(row, 3,
                             new QTableWidgetItem(QString::number(t->getRouteId())));

        // Use getStartTime() — Trip.h has no getScheduledStartTime()
        m_tripTable->setItem(row, 4,
                             new QTableWidgetItem(
                                 QString::fromUtf8(
                                     t->getStartTime().toString24h().c_str())));

        QString status;
        switch (t->getStatus()) {
        case TripStatus::SCHEDULED:   status = "Scheduled";   break;
        case TripStatus::IN_PROGRESS: status = "In Progress"; break;
        case TripStatus::COMPLETED:   status = "Completed";   break;
        case TripStatus::CANCELLED:   status = "Cancelled";   break;
        default:                      status = "Unknown";
        }
        m_tripTable->setItem(row, 5, new QTableWidgetItem(status));
    }
}