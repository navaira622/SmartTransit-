// LiveMapWindow.cpp
// Fixed: GeoCoordinate::latitude and longitude are private.
// Use public getters: pos.getLatitude(), pos.getLongitude()
#include "gui/LiveMapWindow.h"
#include "controllers/FleetController.h"
#include "entities/Vehicle.h"
#include "utilities/GeoCoordinate.h"
#include <QPainter>
#include <QPaintEvent>

LiveMapWindow::LiveMapWindow(QWidget* parent)
    : QWidget(parent), m_tick(0)
{
    setMinimumSize(600, 450);

    // Spec requirement: QTimer refreshes positions every 5 s
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout,
            this, &LiveMapWindow::refreshPositions);
    m_timer->start(5000);
}

LiveMapWindow::~LiveMapWindow()
{
    m_timer->stop();
}

void LiveMapWindow::refreshPositions()
{
    ++m_tick;
    update();   // triggers paintEvent
}

void LiveMapWindow::paintEvent(QPaintEvent* /*event*/)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    drawBackground(p);
    drawRoutes(p);
    drawStops(p);
    drawVehicles(p);
}

void LiveMapWindow::drawBackground(QPainter& p)
{
    p.fillRect(rect(), QColor(30, 34, 45));

    // Faint grid
    p.setPen(QPen(QColor(50, 55, 70), 1));
    for (int x = 0; x < width();  x += 50) p.drawLine(x, 0, x, height());
    for (int y = 0; y < height(); y += 50) p.drawLine(0, y, width(), y);

    // Title
    p.setPen(QColor(200, 220, 255));
    p.setFont(QFont("Courier", 12, QFont::Bold));
    p.drawText(10, 20, "ABC City — Live Transit Map");

    p.setFont(QFont("Courier", 8));
    p.setPen(QColor(120, 140, 180));
    p.drawText(10, 36,
               QString("Auto-refresh: 5 s  |  Vehicles loaded: %1")
                   .arg(FleetController::getInstance().getTotalVehicles()));
}

void LiveMapWindow::drawRoutes(QPainter& p)
{
    // Schematic fixed routes for visual demo.
    // A full implementation would read from RouteController stops.
    struct RouteLine { QColor colour; QVector<QPoint> pts; };

    QVector<RouteLine> routes = {
                                 { QColor(66, 135, 245),
                                  {{80,80},{200,80},{320,160},{440,200},{560,200}} },
                                 { QColor(52, 211, 153),
                                  {{80,300},{180,260},{300,220},{420,240},{540,300}} },
                                 { QColor(251, 191, 36),
                                  {{160,50},{160,160},{160,280},{160,400}} },
                                 };

    for (auto& r : routes) {
        p.setPen(QPen(r.colour, 4, Qt::SolidLine,
                      Qt::RoundCap, Qt::RoundJoin));
        for (int i = 0; i + 1 < r.pts.size(); ++i)
            p.drawLine(r.pts[i], r.pts[i+1]);
    }
}

void LiveMapWindow::drawStops(QPainter& p)
{
    QVector<QPoint> stops = {
        {80,80},{200,80},{320,160},{440,200},{560,200},
        {80,300},{300,220},{540,300},
        {160,50},{160,280},{160,400}
    };
    p.setPen(QPen(Qt::white, 2));
    p.setBrush(QColor(30, 34, 45));
    for (auto& pt : stops)
        p.drawEllipse(pt, 6, 6);
}

void LiveMapWindow::drawVehicles(QPainter& p)
{
    auto colourFor = [](const QString& cat) -> QColor {
        if (cat == "CityBus")        return QColor(66, 135, 245);
        if (cat == "MetroTrain")     return QColor(52, 211, 153);
        if (cat == "RideHailCar")    return QColor(251, 191, 36);
        if (cat == "FreightTruck")   return QColor(239, 68, 68);
        if (cat.contains("Scooter")) return QColor(167, 139, 250);
        return QColor(200, 200, 200);
    };

    int cx = width()  / 2;
    int cy = height() / 2;

    DynamicArray<Vehicle*> vehicles =
        FleetController::getInstance().getAllVehicles();

    if (vehicles.size() == 0) {
        QVector<QPoint> demoPath = {{80,80},{200,80},{320,160},{440,200},{560,200}};
        int idx = m_tick % demoPath.size();
        QPoint bus = demoPath[idx];
        p.setBrush(QColor(66,135,245));
        p.setPen(QPen(Qt::white, 1));
        p.drawEllipse(bus, 8, 8);
        p.setPen(Qt::white);
        p.drawText(bus.x() + 11, bus.y() + 4, "DEMO-BUS");

        QPoint cab(80 + ((m_tick * 35) % qMax(1, width() - 160)), 300);
        p.setBrush(QColor(251,191,36));
        p.setPen(QPen(Qt::white, 1));
        p.drawEllipse(cab, 7, 7);
        p.setPen(Qt::white);
        p.drawText(cab.x() + 10, cab.y() + 4, "DEMO-CAR");
    }

    for (int i = 0; i < vehicles.size(); ++i) {
        Vehicle* v = vehicles[i];
        if (!v) continue;

        GeoCoordinate pos = v->getCurrentPosition();

        // FIX: use public getters, not private fields
        double lat = pos.getLatitude();
        double lon = pos.getLongitude();

        // Simple linear projection (lat/lon → pixel)
        int px = cx + (int)((lon / 180.0) * (width()  / 2));
        int py = cy - (int)((lat /  90.0) * (height() / 2));

        // Visual movement so the live map is not static during demo/testing.
        px += ((m_tick * (8 + i * 3)) % 70) - 35;
        py += ((m_tick * (5 + i * 2)) % 50) - 25;

        // Clamp to window bounds
        px = qBound(10, px, width()  - 10);
        py = qBound(10, py, height() - 10);

        QString cat = QString::fromUtf8(v->getVehicleCategory().c_str());
        QColor  col = colourFor(cat);

        // Glow ring
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(col.red(), col.green(), col.blue(), 60));
        p.drawEllipse(QPoint(px, py), 10, 10);

        // Solid dot
        p.setBrush(col);
        p.setPen(QPen(Qt::white, 1));
        p.drawEllipse(QPoint(px, py), 6, 6);

        // Label
        p.setPen(Qt::white);
        p.setFont(QFont("Courier", 7));
        p.drawText(px + 9, py + 4,
                   QString::fromUtf8(v->getRegistrationNo().c_str()));
    }

    // Legend
    QVector<QPair<QString,QColor>> legend = {
                                              {"CityBus",      QColor(66,135,245)},
                                              {"MetroTrain",   QColor(52,211,153)},
                                              {"RideHailCar",  QColor(251,191,36)},
                                              {"FreightTruck", QColor(239,68,68)},
                                              {"E-Scooter",    QColor(167,139,250)},
                                              };
    int lx = width() - 130, ly = 20;
    p.setFont(QFont("Courier", 8));
    for (auto& [label, col] : legend) {
        p.setPen(Qt::NoPen);
        p.setBrush(col);
        p.drawEllipse(lx, ly, 10, 10);
        p.setPen(Qt::white);
        p.drawText(lx + 14, ly + 9, label);
        ly += 18;
    }
}