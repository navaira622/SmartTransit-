#pragma once
#include "utilities/CustomString.h"
#include "datastructs/DynamicArray.h"
#include "entities/Vehicle.h"
#include "entities/Trip.h"
#include "entities/Route.h"
#include "entities/Ticket.h"
#include "entities/Passenger.h"
#include "entities/Incident.h"
#include "entities/CityBus.h"
#include "entities/MetroTrain.h"
#include "entities/RideHailCar.h"
#include "entities/FreightTruck.h"
#include "entities/ElectricScooter.h"
#include "exceptions/FileCorruptionException.h"
#include "exceptions/FileNotFoundException.h"
#include <fstream>

class FileController {
private:
    static FileController* instance;
    CustomString m_basePath;
    FileController();
    int computeChecksum(int count);
    Vehicle* createVehicleByType(const CustomString& type);

public:
    static FileController& getInstance();

    // ================= CORE =================
    void setBasePath(const CustomString& path);
    void logAction(const CustomString& action,
                   const CustomString& user = "SYSTEM");

    // ================= VEHICLES =================
    void saveVehicle(Vehicle* v);
    void saveAllVehicles(const DynamicArray<Vehicle*>& vehicles);
    void loadAllVehicles(DynamicArray<Vehicle*>& vehicles);

    // ================= ROUTES =================
    void saveRoute(Route* r);
    void saveAllRoutes(const DynamicArray<Route*>& routes);
    void loadAllRoutes(DynamicArray<Route*>& routes);

    // ================= TRIPS =================
    void saveTrip(Trip* t);
    void saveAllTrips(const DynamicArray<Trip*>& trips);
    void loadAllTrips(DynamicArray<Trip*>& trips);

    // ================= TICKETS =================
    void saveTicket(Ticket* t);

    // ================= PASSENGERS =================
    void savePassenger(Passenger* p);

    // ================= INCIDENTS =================
    void saveIncident(Incident* i);

    // ================= BACKUP =================
    void createBackup(const CustomString& filename);
    void restoreBackup(const CustomString& filename);

    // ================= CSV EXPORT =================
    void exportRoutesCSV(const DynamicArray<Route*>& routes);
    void exportTripsCSV(const DynamicArray<Trip*>& trips);
};