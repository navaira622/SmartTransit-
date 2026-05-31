# SmartTransit EMS

SmartTransit EMS is a C++17 / Qt 6 Widgets Object-Oriented Programming semester project for an Enterprise Mobility and Fleet Management System.

## Build in Qt Creator

1. Open `CMakeLists.txt` in Qt Creator.
2. Select a Qt 6.4+ Desktop kit, preferably MinGW 64-bit or MSVC 2022.
3. Configure the project.
4. Build and Run.

## Demo Login

- Username: `admin`, Password: `admin`, Role: `Admin`
- Username: `driver`, Password: `driver`, Role: `Driver`
- Username: `dispatcher`, Password: `dispatcher`, Role: `Dispatcher`

## Implemented Modules

- Custom utility layer: `CustomString`, `CustomDate`, `CustomTime`, `GeoCoordinate`.
- Custom data structures: `DynamicArray`, `LinkedList`, `MinHeap`, `Graph`.
- Entity hierarchy: vehicles, staff, tickets, routes, trips, incidents, reports, payments, notifications.
- Controllers: app, auth, fleet, route, trip, dispatch, ticketing, payment, staff, maintenance, incident, report, file.
- Qt Widgets GUI: login, dashboard, live map, fleet, trip scheduler, route builder, dispatch console, ticketing, staff, maintenance, reports, vehicle profile.
- File persistence: binary save/load helpers, activity log, CSV export.

## Notes

This project is structured for academic review. Business logic is kept in controllers/entities; GUI classes call controllers and handle user feedback.
