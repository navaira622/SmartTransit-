#pragma once

#include "datastructs/DynamicArray.h"
#include "entities/Route.h"
#include "entities/Stop.h"

class RouteController {
private:
    DynamicArray<Route*> m_routes;
    DynamicArray<Stop*> m_stops;

    static RouteController* instance;

    RouteController();

public:
    static RouteController& getInstance();

    ~RouteController();

    // Route management
    void addRoute(Route* route);
    bool removeRoute(int routeId);

    Route* findRouteById(int routeId) const;

    // Stop management
    void addStop(Stop* stop);
    bool removeStop(int stopId);

    Stop* findStopById(int stopId) const;

    double calculateRouteDistance(Route* route) const;

    int getTotalRoutes() const;
    DynamicArray<Route*> getAllRoutes() const;
    DynamicArray<Stop*> getAllStops() const;

    // Internal use for startup persistence loading.
    DynamicArray<Route*>& routesRef();
};