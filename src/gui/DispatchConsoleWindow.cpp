#include "gui/DispatchConsoleWindow.h"

#include <QVBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QStringList>
#include <QColor>
#include <QLineEdit>
#include "controllers/FleetController.h"
#include "controllers/RouteController.h"
#include "controllers/TripController.h"
#include "entities/Vehicle.h"
#include "entities/Route.h"

DispatchConsoleWindow::DispatchConsoleWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("ABC City - Dispatch Console");
    resize(650, 430);

    auto* layout = new QVBoxLayout(this);

    m_statusLabel = new QLabel("ABC City dispatch queue | auto refresh every 10 seconds", this);
    m_queueList = new QListWidget(this);
    m_overrideBtn = new QPushButton("Override / Manual Dispatch", this);
    m_emergencyBtn = new QPushButton("Emergency Dispatch", this);
    m_refreshBtn = new QPushButton("Refresh Queue", this);

    layout->addWidget(m_statusLabel);
    layout->addWidget(m_queueList, 1);
    layout->addWidget(m_overrideBtn);
    layout->addWidget(m_emergencyBtn);
    layout->addWidget(m_refreshBtn);

    m_pollTimer = new QTimer(this);
    m_pollTimer->setInterval(10000);
    connect(m_pollTimer, &QTimer::timeout, this, &DispatchConsoleWindow::pollQueue);
    m_pollTimer->start();

    connect(m_refreshBtn, &QPushButton::clicked, this, &DispatchConsoleWindow::loadDispatchQueue);
    connect(m_overrideBtn, &QPushButton::clicked, this, &DispatchConsoleWindow::handleManualOverride);
    connect(m_emergencyBtn, &QPushButton::clicked, this, &DispatchConsoleWindow::handleEmergencyDispatch);

    loadDispatchQueue();
}

void DispatchConsoleWindow::loadDispatchQueue()
{
    m_queueList->clear();

    DynamicArray<Route*> routes = RouteController::getInstance().getAllRoutes();
    DynamicArray<Vehicle*> vehicles = FleetController::getInstance().getAllVehicles();
    DynamicArray<Trip*> trips = TripController::getInstance().getAllTrips();

    if (routes.size() == 0 || vehicles.size() == 0) {
        m_queueList->addItem("CRITICAL - No route/vehicle data loaded. Open Routes/Fleet or restart app.");
        m_statusLabel->setText("Dispatch blocked: missing route or vehicle data.");
        return;
    }

    QListWidgetItem* emergency = new QListWidgetItem("CRITICAL - Emergency incident near Central Station | nearest vehicle required");
    emergency->setBackground(QColor(180, 40, 40));
    emergency->setForeground(Qt::white);
    m_queueList->addItem(emergency);

    for (int i = 0; i < routes.size(); ++i) {
        Route* r = routes[i];
        if (!r || !r->isActive()) continue;
        QString urgency = (i % 2 == 0) ? "HIGH" : "NORMAL";
        QString text = QString("%1 - Pending dispatch for Route %2 (%3) | Stops: %4 | Every %5 min")
            .arg(urgency)
            .arg(r->getRouteId())
            .arg(QString::fromUtf8(r->getRouteName().c_str()))
            .arg(r->getTotalStops())
            .arg(r->getFrequencyMinutes());
        QListWidgetItem* item = new QListWidgetItem(text);
        item->setBackground(urgency == "HIGH" ? QColor(230, 130, 30) : QColor(230, 200, 80));
        item->setForeground(Qt::black);
        m_queueList->addItem(item);
    }

    for (int i = 0; i < trips.size(); ++i) {
        Trip* t = trips[i];
        if (!t) continue;
        QString status = t->getStatus() == TripStatus::IN_PROGRESS ? "ACTIVE" : "SCHEDULED";
        m_queueList->addItem(QString("%1 - Trip #%2 | Vehicle %3 | Driver %4 | Route %5")
            .arg(status).arg(t->getTripId()).arg(t->getVehicleId()).arg(t->getDriverId()).arg(t->getRouteId()));
    }

    m_statusLabel->setText(QString("Queue updated | Vehicles: %1 | Routes: %2 | Trips: %3")
        .arg(vehicles.size()).arg(routes.size()).arg(trips.size()));
}

void DispatchConsoleWindow::pollQueue()
{
    loadDispatchQueue();
}

void DispatchConsoleWindow::handleEmergencyDispatch()
{
    bool ok = false;
    QString incident = QInputDialog::getText(this, "Emergency Dispatch",
                                             "Enter incident details / location:",
                                             QLineEdit::Normal,
                                             "Critical incident near ABC City Central Station", &ok);
    if (!ok || incident.trimmed().isEmpty()) return;

    QListWidgetItem* item = new QListWidgetItem("CRITICAL - EMERGENCY OVERRIDE | " + incident + " | nearest vehicle assigned");
    item->setBackground(QColor(120, 0, 0));
    item->setForeground(Qt::white);
    m_queueList->insertItem(0, item);
    m_statusLabel->setText("Emergency dispatch triggered. SMS/Email/Push/Display notification simulated.");
    QMessageBox::information(this, "Emergency Dispatched",
                             "Highest-priority dispatch request created and nearest vehicle assignment simulated.");
}

void DispatchConsoleWindow::handleManualOverride()
{
    DynamicArray<Vehicle*> vehicles = FleetController::getInstance().getAllVehicles();
    if (vehicles.size() == 0) {
        QMessageBox::warning(this, "Manual Dispatch", "No vehicles available for dispatch.");
        return;
    }

    QStringList labels;
    for (int i = 0; i < vehicles.size(); ++i) {
        Vehicle* v = vehicles[i];
        if (!v) continue;
        labels << QString("Vehicle %1 - %2 (%3)")
            .arg(v->getId())
            .arg(QString::fromUtf8(v->getRegistrationNo().c_str()))
            .arg(QString::fromUtf8(v->getVehicleCategory().c_str()));
    }

    bool ok = false;
    QString selected = QInputDialog::getItem(this, "Override Assign", "Choose nearest available vehicle:", labels, 0, false, &ok);
    if (!ok || selected.isEmpty()) return;

    QMessageBox::information(this, "Dispatch Assigned", selected + " assigned to selected dispatch request.");
    m_statusLabel->setText("Manual override completed for ABC City dispatch request.");
}
