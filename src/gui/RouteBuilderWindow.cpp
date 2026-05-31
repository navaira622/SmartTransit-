#include "gui/RouteBuilderWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QLabel>
#include <QString>

#include "controllers/RouteController.h"
#include "controllers/FileController.h"
#include "entities/Route.h"
#include "utilities/GeoCoordinate.h"

RouteBuilderWindow::RouteBuilderWindow(QWidget* parent)
    : QWidget(parent)
{
    setupUI();
    refreshRoutes();
}

RouteBuilderWindow::~RouteBuilderWindow()
{
    for (int i = 0; i < stops.size(); i++)
        delete stops[i];
    stops.clear();
}

void RouteBuilderWindow::setupUI()
{
    routeList = new QListWidget(this);
    stopList = new QListWidget(this);

    addRouteBtn = new QPushButton("Create Route From Stops", this);
    addBtn = new QPushButton("Add Stop", this);
    removeBtn = new QPushButton("Remove Stop", this);
    calcBtn = new QPushButton("Calculate Distance", this);

    auto* btnLayout = new QHBoxLayout();
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(removeBtn);
    btnLayout->addWidget(calcBtn);
    btnLayout->addWidget(addRouteBtn);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("Saved Routes", this));
    layout->addWidget(routeList, 1);
    layout->addWidget(new QLabel("New Route Stops", this));
    layout->addWidget(stopList, 1);
    layout->addLayout(btnLayout);

    setLayout(layout);

    connect(addRouteBtn, &QPushButton::clicked, this, &RouteBuilderWindow::addRoute);
    connect(addBtn, &QPushButton::clicked, this, &RouteBuilderWindow::addStop);
    connect(removeBtn, &QPushButton::clicked, this, &RouteBuilderWindow::removeStop);
    connect(calcBtn, &QPushButton::clicked, this, &RouteBuilderWindow::calculateDistance);
}

void RouteBuilderWindow::refreshRoutes()
{
    routeList->clear();
    DynamicArray<Route*> routes = RouteController::getInstance().getAllRoutes();
    if (routes.size() == 0) {
        routeList->addItem("No routes found. Add stops below and create a route.");
        return;
    }

    for (int i = 0; i < routes.size(); ++i) {
        Route* r = routes[i];
        if (!r) continue;
        routeList->addItem(QString("%1 | %2 | Stops: %3 | Distance: %4 km | Every %5 min")
            .arg(r->getId())
            .arg(QString::fromUtf8(r->getRouteName().c_str()))
            .arg(r->getTotalStops())
            .arg(r->getTotalDistanceKm(), 0, 'f', 2)
            .arg(r->getFrequencyMinutes()));
    }
}

void RouteBuilderWindow::addRoute()
{
    if (stops.size() < 2) {
        QMessageBox::warning(this, "Route Error", "Add at least 2 stops before creating a route.");
        return;
    }

    bool ok = false;
    int id = QInputDialog::getInt(this, "Route ID", "Enter Route ID:", 400, 1, 999999, 1, &ok);
    if (!ok) return;

    QString name = QInputDialog::getText(this, "Route Name", "Enter Route Name:", QLineEdit::Normal, "New Route", &ok);
    if (!ok || name.trimmed().isEmpty()) return;

    int freq = QInputDialog::getInt(this, "Frequency", "Scheduled frequency in minutes:", 15, 1, 240, 1, &ok);
    if (!ok) return;

    Route* route = new Route(id, CustomString(name.toUtf8().constData()));
    route->setFrequency(freq);

    RouteController& ctrl = RouteController::getInstance();
    for (int i = 0; i < stops.size(); ++i) {
        Stop* s = stops[i];
        if (!s) continue;
        route->addStop(s);
        ctrl.addStop(s);
    }
    stops.clear();
    stopList->clear();

    ctrl.addRoute(route);
    FileController::getInstance().saveAllRoutes(ctrl.getAllRoutes());
    refreshRoutes();

    QMessageBox::information(this, "Route Saved", "Route has been created and is now available in Trips.");
}

void RouteBuilderWindow::addStop()
{
    bool ok;
    QString name = QInputDialog::getText(this, "Add Stop", "Stop Name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    double lat = QInputDialog::getDouble(this, "Latitude", "Enter Latitude (-90 to 90):", 33.6844, -90, 90, 6, &ok);
    if (!ok) return;

    double lon = QInputDialog::getDouble(this, "Longitude", "Enter Longitude (-180 to 180):", 73.0479, -180, 180, 6, &ok);
    if (!ok) return;

    static int nextStopId = 1000;
    Stop* s = new Stop(nextStopId++, CustomString(name.toUtf8().constData()), GeoCoordinate(lat, lon), true);
    stops.append(s);
    stopList->addItem(QString("%1 | %2, %3").arg(name).arg(lat, 0, 'f', 6).arg(lon, 0, 'f', 6));
}

void RouteBuilderWindow::removeStop()
{
    int row = stopList->currentRow();
    if (row < 0 || row >= stops.size()) return;
    delete stops[row];
    stops.remove(row);
    delete stopList->takeItem(row);
}

void RouteBuilderWindow::calculateDistance()
{
    if (stops.size() < 2) {
        QMessageBox::warning(this, "Route Error", "At least 2 stops are required.");
        return;
    }

    double totalDistance = 0.0;
    for (int i = 0; i < stops.size() - 1; i++) {
        totalDistance += stops[i]->getPosition().distanceTo(stops[i + 1]->getPosition());
    }

    QMessageBox::information(this, "Route Distance", "Total Route Distance: " + QString::number(totalDistance, 'f', 2) + " km");
}
