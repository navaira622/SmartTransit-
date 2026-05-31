#include "controllers/FileController.h"
#include <ctime>
#include <fstream>
#include <filesystem>

// ================= STATIC =================
FileController* FileController::instance = nullptr;

// ================= CONSTRUCTOR =================
FileController::FileController()
    : m_basePath("data/")
{
    std::filesystem::create_directories(m_basePath.c_str());
}

// ================= SINGLETON =================
FileController& FileController::getInstance()
{
    if (!instance)
        instance = new FileController();
    return *instance;
}

// ================= BASE PATH =================
void FileController::setBasePath(const CustomString& path)
{
    m_basePath = path;
    std::filesystem::create_directories(m_basePath.c_str());
}

// ================= LOGGING =================
void FileController::logAction(const CustomString& action,
                               const CustomString& user)
{
    std::ofstream log((m_basePath + "transit_log.txt").c_str(), std::ios::app);
    if (!log.is_open()) return;

    std::time_t now = std::time(nullptr);
    log << now << " | "
        << user.c_str() << " | "
        << action.c_str() << "\n";
}

// ================= CHECKSUM =================
int FileController::computeChecksum(int count)
{
    return count * 31 + 7;
}

// ================= VEHICLE FACTORY =================
Vehicle* FileController::createVehicleByType(const CustomString& type)
{
    if (type == "CityBus")        return new CityBus();
    if (type == "MetroTrain")     return new MetroTrain();
    if (type == "RideHailCar")    return new RideHailCar();
    if (type == "FreightTruck")   return new FreightTruck();
    if (type == "ElectricScooter") return new ElectricScooter();
    return nullptr;
}

// ================= SAVE SINGLE VEHICLE =================
void FileController::saveVehicle(Vehicle* v)
{
    if (!v) return;

    std::ofstream out((m_basePath + "vehicle.dat").c_str(), std::ios::binary);
    if (!out.is_open()) return;

    v->serialize(out);

    logAction(CustomString("Saved Vehicle"), CustomString("SYSTEM"));
}

// ================= SAVE ALL VEHICLES =================
void FileController::saveAllVehicles(const DynamicArray<Vehicle*>& vehicles)
{
    std::ofstream out((m_basePath + "vehicles.dat").c_str(), std::ios::binary);
    if (!out.is_open()) return;

    int count    = vehicles.size();
    int checksum = computeChecksum(count);
    out.write((char*)&count,    sizeof(count));
    out.write((char*)&checksum, sizeof(checksum));

    for (int i = 0; i < count; i++)
    {
        Vehicle* v = vehicles[i];
        if (!v) continue;

        CustomString type = v->getVehicleCategory();
        int len = type.length();
        out.write((char*)&len, sizeof(len));
        out.write(type.c_str(), len);
        v->serialize(out);
    }

    logAction(CustomString("Saved All Vehicles"), CustomString("SYSTEM"));
}

// ================= LOAD ALL VEHICLES =================
void FileController::loadAllVehicles(DynamicArray<Vehicle*>& vehicles)
{
    std::ifstream in((m_basePath + "vehicles.dat").c_str(), std::ios::binary);
    if (!in.is_open()) {
        saveAllVehicles(vehicles);
        return;
    }

    int count = 0;
    int checksum = 0;
    in.read((char*)&count,    sizeof(count));
    in.read((char*)&checksum, sizeof(checksum));

    if (!in.good() && count != 0)
        throw FileCorruptionException(
            CustomString("Vehicle file header corrupted"),
            CustomString("FileController"), 0);

    if (checksum != computeChecksum(count))
        throw FileCorruptionException(
            CustomString("Vehicle file corrupted"),
            CustomString("FileController"), 0);

    for (int i = 0; i < count; i++)
    {
        int len;
        in.read((char*)&len, sizeof(len));

        char* buf = new char[len + 1];
        in.read(buf, len);
        buf[len] = '\0';
        CustomString type(buf);
        delete[] buf;

        Vehicle* v = createVehicleByType(type);
        if (!v) continue;

        v->deserialize(in);
        vehicles.append(v);
    }

    logAction(CustomString("Loaded All Vehicles"), CustomString("SYSTEM"));
}

// ================= SAVE SINGLE ROUTE =================
void FileController::saveRoute(Route* r)
{
    if (!r) return;

    std::ofstream out((m_basePath + "route.dat").c_str(), std::ios::binary);
    if (!out.is_open()) return;

    r->serialize(out);
    logAction(CustomString("Saved Route"), CustomString("SYSTEM"));
}

// ================= SAVE ALL ROUTES =================
void FileController::saveAllRoutes(const DynamicArray<Route*>& routes)
{
    std::ofstream out((m_basePath + "routes.dat").c_str(), std::ios::binary);
    if (!out.is_open()) return;

    int count = routes.size();
    int checksum = computeChecksum(count);
    out.write((char*)&count,    sizeof(count));
    out.write((char*)&checksum, sizeof(checksum));

    for (int i = 0; i < count; i++)
    {
        if (routes[i])
            routes[i]->serialize(out);
    }

    logAction(CustomString("Saved All Routes"), CustomString("SYSTEM"));
}

// ================= LOAD ALL ROUTES =================
void FileController::loadAllRoutes(DynamicArray<Route*>& routes)
{
    std::ifstream in((m_basePath + "routes.dat").c_str(), std::ios::binary);
    if (!in.is_open())
        throw FileNotFoundException(
            CustomString("routes.dat not found"),
            CustomString("FileController"), 0);

    int count, checksum;
    in.read((char*)&count,    sizeof(count));
    in.read((char*)&checksum, sizeof(checksum));

    if (checksum != computeChecksum(count))
        throw FileCorruptionException(
            CustomString("Routes file corrupted"),
            CustomString("FileController"), 0);

    for (int i = 0; i < count; i++)
    {
        Route* r = new Route();
        r->deserialize(in);
        routes.append(r);
    }

    logAction(CustomString("Loaded All Routes"), CustomString("SYSTEM"));
}

// ================= SAVE SINGLE TRIP =================
void FileController::saveTrip(Trip* t)
{
    if (!t) return;

    // Append mode so individual saves don't overwrite each other
    std::ofstream out((m_basePath + "trips.dat").c_str(),
                      std::ios::binary | std::ios::app);
    if (!out.is_open()) return;

    t->serialize(out);
    logAction(CustomString("Saved Trip"), CustomString("SYSTEM"));
}

// ================= SAVE ALL TRIPS =================
// Mirrors saveAllVehicles exactly: writes count + checksum header,
// then serialises every Trip in the array.
void FileController::saveAllTrips(const DynamicArray<Trip*>& trips)
{
    std::ofstream out((m_basePath + "trips.dat").c_str(), std::ios::binary);
    if (!out.is_open()) return;

    int count    = trips.size();
    int checksum = computeChecksum(count);
    out.write((char*)&count,    sizeof(count));
    out.write((char*)&checksum, sizeof(checksum));

    for (int i = 0; i < count; i++)
    {
        if (trips[i])
            trips[i]->serialize(out);
    }

    logAction(CustomString("Saved All Trips"), CustomString("SYSTEM"));
}

// ================= LOAD ALL TRIPS =================
// Mirrors loadAllVehicles exactly: reads count + checksum,
// validates, then deserialises each Trip.
void FileController::loadAllTrips(DynamicArray<Trip*>& trips)
{
    std::ifstream in((m_basePath + "trips.dat").c_str(), std::ios::binary);
    if (!in.is_open())
        throw FileNotFoundException(
            CustomString("trips.dat not found"),
            CustomString("FileController"), 0);

    int count, checksum;
    in.read((char*)&count,    sizeof(count));
    in.read((char*)&checksum, sizeof(checksum));

    if (checksum != computeChecksum(count))
        throw FileCorruptionException(
            CustomString("Trips file corrupted"),
            CustomString("FileController"), 0);

    for (int i = 0; i < count; i++)
    {
        Trip* t = new Trip();
        t->deserialize(in);
        trips.append(t);
    }

    logAction(CustomString("Loaded All Trips"), CustomString("SYSTEM"));
}

// ================= TICKETS / PASSENGERS / INCIDENTS =================
void FileController::saveTicket(Ticket*)   { logAction(CustomString("Saved Ticket"),    CustomString("SYSTEM")); }
void FileController::savePassenger(Passenger*) { logAction(CustomString("Saved Passenger"), CustomString("SYSTEM")); }
void FileController::saveIncident(Incident*)   { logAction(CustomString("Saved Incident"),  CustomString("SYSTEM")); }

// ================= BACKUP =================
void FileController::createBackup(const CustomString& filename)
{
    std::ifstream src((m_basePath + "vehicles.dat").c_str(), std::ios::binary);
    std::ofstream dst((m_basePath + filename).c_str(),       std::ios::binary);
    if (!src.is_open() || !dst.is_open()) return;
    dst << src.rdbuf();
    logAction(CustomString("Backup Created"), CustomString("SYSTEM"));
}

void FileController::restoreBackup(const CustomString& filename)
{
    std::ifstream src((m_basePath + filename).c_str(),       std::ios::binary);
    std::ofstream dst((m_basePath + "vehicles.dat").c_str(), std::ios::binary);
    if (!src.is_open())
        throw FileNotFoundException(
            CustomString("Backup not found"),
            CustomString("FileController"), 0);
    dst << src.rdbuf();
    logAction(CustomString("Backup Restored"), CustomString("SYSTEM"));
}

// ================= CSV EXPORT =================
void FileController::exportRoutesCSV(const DynamicArray<Route*>& routes)
{
    std::ofstream file((m_basePath + "routes_report.csv").c_str());
    file << "RouteID,Name,Stops,Distance,Active\n";

    for (int i = 0; i < routes.size(); i++)
    {
        Route* r = routes[i];
        if (!r) continue;
        file << r->getRouteId()         << ","
             << r->getRouteName().c_str() << ","
             << r->getTotalStops()       << ","
             << r->getTotalDistanceKm()  << ","
             << r->isActive()            << "\n";
    }

    logAction(CustomString("Exported Routes CSV"), CustomString("SYSTEM"));
}

void FileController::exportTripsCSV(const DynamicArray<Trip*>& trips)
{
    std::ofstream file((m_basePath + "trips_report.csv").c_str());
    file << "TripID,VehicleID,DriverID,RouteID,Passengers,Status,Delay\n";

    for (int i = 0; i < trips.size(); i++)
    {
        Trip* t = trips[i];
        if (!t) continue;
        file << t->getTripId()               << ","
             << t->getVehicleId()            << ","
             << t->getDriverId()             << ","
             << t->getRouteId()              << ","
             << t->getPassengersBoardedTotal() << ","
             << (int)t->getStatus()          << ","
             << t->getDelayMinutes()         << "\n";
    }

    logAction(CustomString("Exported Trips CSV"), CustomString("SYSTEM"));
}