#include "controllers/AppController.h"

#include "controllers/AuthController.h"
#include "controllers/FileController.h"
#include "controllers/RouteController.h"
#include "controllers/FleetController.h"
#include "controllers/TripController.h"
#include "entities/Route.h"
#include "entities/CityBus.h"
#include "entities/MetroTrain.h"
#include "entities/RideHailCar.h"
#include "entities/FreightTruck.h"
#include "entities/ElectricScooter.h"
#include "entities/Trip.h"
#include "utilities/CustomTime.h"
#include "entities/Stop.h"
#include "utilities/GeoCoordinate.h"

#include <QDebug>
#include <QDir>

AppController* AppController::instance = nullptr;

AppController::AppController()
{
    qDebug() << "AppController constructed";
}

AppController& AppController::getInstance()
{
    if (!instance)
        instance = new AppController();
    return *instance;
}

static bool routesAreUsable()
{
    DynamicArray<Route*> all = RouteController::getInstance().getAllRoutes();
    if (all.size() == 0) return false;
    for (int i = 0; i < all.size(); ++i) {
        if (all[i] && all[i]->isActive() && all[i]->getTotalStops() >= 2)
            return true;
    }
    return false;
}

static void clearRoutesWithoutDeletingStops()
{
    DynamicArray<Route*>& ref = RouteController::getInstance().routesRef();
    for (int i = 0; i < ref.size(); ++i) delete ref[i];
    ref.clear();
}

static void seedDefaultRoutes()
{
    RouteController& routes = RouteController::getInstance();
    if (routesAreUsable())
        return;

    clearRoutesWithoutDeletingStops();

    Stop* central   = new Stop(1, "Central Station",     GeoCoordinate(33.6844, 73.0479), true);
    Stop* blueMall  = new Stop(2, "Blue Area",           GeoCoordinate(33.7077, 73.0498), true);
    Stop* uni       = new Stop(3, "University Gate",     GeoCoordinate(33.6516, 73.1566), true);
    Stop* airport   = new Stop(4, "Airport Terminal",    GeoCoordinate(33.5607, 72.8516), true);
    Stop* hospital  = new Stop(5, "City Hospital",       GeoCoordinate(33.6995, 73.0363), true);
    Stop* depot     = new Stop(6, "Transit Depot",       GeoCoordinate(33.6261, 73.0714), false);

    routes.addStop(central);
    routes.addStop(blueMall);
    routes.addStop(uni);
    routes.addStop(airport);
    routes.addStop(hospital);
    routes.addStop(depot);

    Route* r1 = new Route(101, "Blue Line - Central to University");
    r1->setFrequency(15);
    r1->addStop(central);
    r1->addStop(blueMall);
    r1->addStop(uni);
    routes.addRoute(r1);

    Route* r2 = new Route(202, "Airport Express");
    r2->setFrequency(20);
    r2->addStop(central);
    r2->addStop(depot);
    r2->addStop(airport);
    routes.addRoute(r2);

    Route* r3 = new Route(303, "Hospital Loop");
    r3->setFrequency(10);
    r3->addStop(central);
    r3->addStop(hospital);
    r3->addStop(blueMall);
    r3->addStop(central);
    routes.addRoute(r3);
}

static void seedDefaultFleet()
{
    FleetController& fleet = FleetController::getInstance();
    if (fleet.getTotalVehicles() > 0) return;

    CityBus* bus = new CityBus();
    bus->configureBasicInfo("ABC-BUS-101", "Yutong", "CityLine", 60, GeoCoordinate(33.6844, 73.0479));
    fleet.addVehicleSystem(bus);

    MetroTrain* metro = new MetroTrain();
    metro->configureBasicInfo("ABC-METRO-202", "CRRC", "MetroLink", 300, GeoCoordinate(33.7077, 73.0498));
    fleet.addVehicleSystem(metro);

    RideHailCar* car = new RideHailCar();
    car->configureBasicInfo("ABC-CAR-303", "Toyota", "Hybrid", 4, GeoCoordinate(33.6516, 73.1566));
    fleet.addVehicleSystem(car);

    FreightTruck* truck = new FreightTruck();
    truck->configureBasicInfo("ABC-TRUCK-404", "Hino", "Cargo", 2, GeoCoordinate(33.6261, 73.0714));
    fleet.addVehicleSystem(truck);

    ElectricScooter* scooter = new ElectricScooter();
    scooter->configureBasicInfo("ABC-SCOOT-505", "Segway", "E-Scooter", 1, GeoCoordinate(33.6995, 73.0363));
    fleet.addVehicleSystem(scooter);

    fleet.saveFleet();
}

static void seedDefaultTrips()
{
    TripController& trips = TripController::getInstance();
    if (trips.getTotalTrips() > 0) return;
    trips.createTrip(new Trip(1, 1, 1001, 101, CustomTime(8, 0, 0)));
    trips.createTrip(new Trip(2, 2, 1002, 202, CustomTime(9, 30, 0)));
    trips.saveTrips();
}

void AppController::initialise()
{
    qDebug() << "SmartTransit System: Initialising core services...";

    AuthController::getInstance().initialise();

    QDir().mkpath("data");
    FileController::getInstance().setBasePath(CustomString("data/"));

    FleetController& fleetCtrl = FleetController::getInstance();
    try { fleetCtrl.loadFleet(); } catch (...) { }
    seedDefaultFleet();

    RouteController& routeCtrl = RouteController::getInstance();
    try { FileController::getInstance().loadAllRoutes(routeCtrl.routesRef()); } catch (...) { }
    seedDefaultRoutes();
    FileController::getInstance().saveAllRoutes(routeCtrl.getAllRoutes());

    TripController& tripCtrl = TripController::getInstance();
    try { tripCtrl.loadTrips(); } catch (...) { }
    seedDefaultTrips();
    FileController::getInstance().logAction(
        CustomString("SYSTEM INITIALISED"),
        CustomString("SYSTEM"));

    qDebug() << "All core controllers initialised.";
}
