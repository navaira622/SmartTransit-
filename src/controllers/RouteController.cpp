#include "controllers/RouteController.h"
#include "controllers/FileController.h"
#include "utilities/GeoCoordinate.h"
#include <QDebug>

// ================= STATIC INSTANCE =================
RouteController* RouteController::instance = nullptr;

// ================= CONSTRUCTOR =================
RouteController::RouteController()
{
    // optional init log
    qDebug() << "RouteController constructed";
}

// ================= DESTRUCTOR =================
RouteController::~RouteController()
{
    // clean routes
    for (int i = 0; i < m_routes.size(); i++)
    {
        delete m_routes[i];
    }
    m_routes.clear();

    // clean stops
    for (int i = 0; i < m_stops.size(); i++)
    {
        delete m_stops[i];
    }
    m_stops.clear();
}

// ================= SINGLETON =================
RouteController& RouteController::getInstance()
{
    if (!instance)
        instance = new RouteController();

    return *instance;
}

// ================= ROUTE MANAGEMENT =================
void RouteController::addRoute(Route* route)
{
    if (!route) return;

    m_routes.append(route);

    FileController::getInstance().saveAllRoutes(m_routes);
    FileController::getInstance().logAction(
        CustomString("Route added"),
        CustomString("SYSTEM")
        );
}

bool RouteController::removeRoute(int routeId)
{
    for (int i = 0; i < m_routes.size(); i++)
    {
        Route* r = m_routes[i];

        if (r && r->getId() == routeId)
        {
            FileController::getInstance().logAction(
                CustomString("Route removed"),
                CustomString("SYSTEM")
                );

            delete r;
            m_routes.remove(i);
            return true;
        }
    }

    return false;
}

Route* RouteController::findRouteById(int routeId) const
{
    for (int i = 0; i < m_routes.size(); i++)
    {
        Route* r = m_routes[i];

        if (r && r->getId() == routeId)
        {
            return r;
        }
    }

    return nullptr;
}

// ================= STOP MANAGEMENT =================
void RouteController::addStop(Stop* stop)
{
    if (!stop) return;

    m_stops.append(stop);

    FileController::getInstance().logAction(
        CustomString("Stop added"),
        CustomString("SYSTEM")
        );
}

bool RouteController::removeStop(int stopId)
{
    for (int i = 0; i < m_stops.size(); i++)
    {
        Stop* s = m_stops[i];

        if (s && s->getId() == stopId)
        {
            FileController::getInstance().logAction(
                CustomString("Stop removed"),
                CustomString("SYSTEM")
                );

            delete s;
            m_stops.remove(i);
            return true;
        }
    }

    return false;
}

Stop* RouteController::findStopById(int stopId) const
{
    for (int i = 0; i < m_stops.size(); i++)
    {
        Stop* s = m_stops[i];

        if (s && s->getId() == stopId)
        {
            return s;
        }
    }

    return nullptr;
}

// ================= ROUTE DISTANCE =================
double RouteController::calculateRouteDistance(Route* route) const
{
    if (!route) return 0.0;

    LinkedList<Stop*> stops = route->getStops();
    double total = 0.0;

    for (int i = 0; i < stops.size() - 1; i++)
    {
        Stop* a = stops[i];
        Stop* b = stops[i + 1];

        if (a && b)
        {
            total += a->getPosition().distanceTo(b->getPosition());
        }
    }

    return total;
}

// ================= STATS =================
int RouteController::getTotalRoutes() const
{
    return m_routes.size();
}

DynamicArray<Route*> RouteController::getAllRoutes() const
{
    return m_routes;
}
DynamicArray<Stop*> RouteController::getAllStops() const
{
    return m_stops;
}

DynamicArray<Route*>& RouteController::routesRef()
{
    return m_routes;
}
