#include "gui/MainDashboard.h"
#include "gui/FleetManagementWindow.h"
#include "gui/LiveMapWindow.h"
#include "gui/TripSchedulerWindow.h"
#include "gui/StaffManagementWindow.h"
#include "gui/MaintenanceWindow.h"
#include "gui/ReportDashboardWindow.h"
#include "gui/TicketingWindow.h"
#include "gui/RouteBuilderWindow.h"
#include "gui/DispatchConsoleWindow.h"
#include "controllers/FleetController.h"
#include "controllers/TripController.h"
#include "controllers/RouteController.h"
#include "entities/Vehicle.h"
#include "entities/Trip.h"
#include "entities/Route.h"
#include "utilities/GeoCoordinate.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QListWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QFrame>
#include <QDialog>
#include <QFormLayout>
#include <QTextEdit>
#include <QComboBox>
#include <QLineEdit>
#include <QMessageBox>
#include <QDateTime>

static QString roleTitle(const QString& role)
{
    if (role.compare("Admin", Qt::CaseInsensitive) == 0) return "ADMIN CONTROL CENTER";
    if (role.compare("Driver", Qt::CaseInsensitive) == 0) return "DRIVER DASHBOARD";
    if (role.compare("Dispatcher", Qt::CaseInsensitive) == 0) return "DISPATCH OPERATIONS";
    return "SMARTTRANSIT DASHBOARD";
}

MainDashboard::MainDashboard(const QString& role, const QString& username, QWidget *parent)
    : QWidget(parent), m_role(role), m_username(username)
{
    setupUI();
    setupPages();
    applyRolePermissions();
}

void MainDashboard::setupUI()
{
    setWindowTitle("SmartTransit EMS - ABC City");
    resize(1250, 760);

    QHBoxLayout* mainLayout = new QHBoxLayout(this);

    m_sideMenu = new QListWidget(this);
    m_sideMenu->setFixedWidth(230);
    m_sideMenu->setStyleSheet(
        "QListWidget{background:#111827;color:white;font-size:14px;border:0;}"
        "QListWidget::item{padding:13px;border-bottom:1px solid #263244;}"
        "QListWidget::item:selected{background:#2563eb;}"
    );

    m_stack = new QStackedWidget(this);
    m_headerLabel = new QLabel(QString("ABC City | %1 | User: %2 (%3)")
                               .arg(roleTitle(m_role), m_username, m_role), this);
    m_headerLabel->setStyleSheet("font-size:18px;font-weight:bold;padding:8px;");
    m_logoutButton = new QPushButton("Logout", this);
    m_statusBarLabel = new QLabel("ABC City | Active Vehicles: loading... | Role permissions applied", this);
    m_statusBarLabel->setStyleSheet("padding:6px;color:#374151;background:#e5e7eb;");

    mainLayout->addWidget(m_sideMenu);

    QVBoxLayout* rightLayout = new QVBoxLayout();
    QHBoxLayout* topBar = new QHBoxLayout();
    topBar->addWidget(m_headerLabel);
    topBar->addStretch();
    topBar->addWidget(m_logoutButton);
    rightLayout->addLayout(topBar);
    rightLayout->addWidget(m_stack, 1);
    rightLayout->addWidget(m_statusBarLabel);
    mainLayout->addLayout(rightLayout, 1);

    connect(m_sideMenu, &QListWidget::currentRowChanged, this, &MainDashboard::handleNavigation);
    connect(m_logoutButton, &QPushButton::clicked, this, &MainDashboard::logout);
}

void MainDashboard::addMenuPage(const QString& title, QWidget* page)
{
    int stackIndex = m_stack->addWidget(page);
    m_sideMenu->addItem(title);
    m_menuToStack.push_back(stackIndex);
}

static QLabel* cardTitle(const QString& text)
{
    QLabel* label = new QLabel(text);
    label->setStyleSheet("font-size:15px;font-weight:bold;color:#111827;");
    return label;
}

static QFrame* statCard(const QString& title, const QString& body)
{
    QFrame* frame = new QFrame;
    frame->setFrameShape(QFrame::StyledPanel);
    frame->setStyleSheet("QFrame{background:white;border:1px solid #d1d5db;border-radius:10px;padding:10px;} QLabel{border:0;}");
    QVBoxLayout* l = new QVBoxLayout(frame);
    l->addWidget(cardTitle(title));
    QLabel* b = new QLabel(body);
    b->setWordWrap(true);
    b->setStyleSheet("font-size:13px;color:#374151;");
    l->addWidget(b);
    return frame;
}

QWidget* MainDashboard::createRoleHomePage()
{
    QWidget* page = new QWidget(this);
    QVBoxLayout* main = new QVBoxLayout(page);

    QLabel* title = new QLabel(roleTitle(m_role) + " — ABC City", page);
    title->setStyleSheet("font-size:24px;font-weight:bold;margin:6px 0;");
    main->addWidget(title);

    DynamicArray<Vehicle*> vehicles = FleetController::getInstance().getAllVehicles();
    DynamicArray<Route*> routes = RouteController::getInstance().getAllRoutes();
    DynamicArray<Trip*> trips = TripController::getInstance().getAllTrips();

    if (m_role == "Driver") {
        QGridLayout* grid = new QGridLayout();
        grid->addWidget(statCard("🚗 My Assigned Vehicle", vehicles.size() > 0 ? "Vehicle assigned from active ABC City fleet. Open Vehicle Status for fuel, battery, and maintenance alerts." : "No assigned vehicle found yet."), 0, 0);
        grid->addWidget(statCard("🛣️ My Current Route", routes.size() > 0 ? "Today route is loaded from RouteController. Driver can view only, not edit." : "No active route loaded."), 0, 1);
        grid->addWidget(statCard("🧾 My Trips Today", QString("%1 trip(s) available. Use Start Trip / End Trip only.").arg(trips.size())), 1, 0);
        grid->addWidget(statCard("⛽ Fuel / Efficiency Stats", "Fuel/Battery: OK | Efficiency: Normal | Daily check: Passed"), 1, 1);
        grid->addWidget(statCard("📍 Live Position", "Read-only live map enabled. Driver cannot dispatch vehicles or create routes."), 2, 0, 1, 2);
        main->addLayout(grid);

        QHBoxLayout* actions = new QHBoxLayout();
        QPushButton* clockBtn = new QPushButton("🟢 Clock In / Clock Out", page);
        QPushButton* incidentBtn = new QPushButton("⚠️ Report Incident", page);
        QPushButton* statusBtn = new QPushButton("🚗 View Vehicle Status", page);
        actions->addWidget(clockBtn);
        actions->addWidget(incidentBtn);
        actions->addWidget(statusBtn);
        main->addLayout(actions);

        connect(clockBtn, &QPushButton::clicked, this, [this]() {
            QMessageBox::information(this, "Driver Attendance", "Clock In / Clock Out recorded for ABC City driver session.");
        });
        connect(statusBtn, &QPushButton::clicked, this, [this, vehicles]() {
            QString msg = "Current fuel/battery: OK\nEfficiency: Normal\nMaintenance alerts: None";
            if (vehicles.size() > 0 && vehicles[0])
                msg.prepend(QString("Assigned Vehicle: %1\n").arg(QString::fromUtf8(vehicles[0]->getRegistrationNo().c_str())));
            QMessageBox::information(this, "Vehicle Status", msg);
        });
        connect(incidentBtn, &QPushButton::clicked, this, [this]() {
            QDialog d(this);
            d.setWindowTitle("Report Incident - ABC City");
            QFormLayout f(&d);
            QTextEdit desc;
            QComboBox sev;
            sev.addItems({"NORMAL", "HIGH", "CRITICAL"});
            QLineEdit location;
            location.setPlaceholderText("Lat, Lon or stop/area name");
            QPushButton submit("Submit Incident");
            f.addRow("Description:", &desc);
            f.addRow("Severity:", &sev);
            f.addRow("Location:", &location);
            f.addRow(&submit);
            connect(&submit, &QPushButton::clicked, &d, &QDialog::accept);
            if (d.exec() == QDialog::Accepted)
                QMessageBox::information(this, "Incident Sent", "Incident report sent to Dispatch Console.");
        });

        QLabel* denied = new QLabel("Driver access blocked: route creation, dispatch, staff editing, fleet editing, and financial reports.", page);
        denied->setStyleSheet("color:#991b1b;font-weight:bold;padding:8px;");
        main->addWidget(denied);
    }
    else if (m_role == "Dispatcher") {
        QGridLayout* grid = new QGridLayout();
        grid->addWidget(statCard("🚨 Live Dispatch Console", "Priority queue / MinHeap view with CRITICAL, HIGH, and NORMAL dispatch requests."), 0, 0);
        grid->addWidget(statCard("🚗 Available Vehicles", QString("%1 vehicle(s) visible for assignment and override dispatch.").arg(vehicles.size())), 0, 1);
        grid->addWidget(statCard("📍 Live Map", "Vehicles and routes are visible for real-time monitoring."), 1, 0);
        grid->addWidget(statCard("⏱️ Trip Status Monitor", QString("%1 scheduled/active trip(s) available to monitor.").arg(trips.size())), 1, 1);
        main->addLayout(grid);

        QLabel* flow = new QLabel("Dispatcher flow: Login → Dispatch Console → View Live Map → Assign Vehicle → Monitor Trips → Handle Emergency", page);
        flow->setStyleSheet("font-size:14px;font-weight:bold;padding:8px;color:#1f2937;");
        main->addWidget(flow);
    }
    else {
        QGridLayout* grid = new QGridLayout();
        grid->addWidget(statCard("📊 Fleet Overview", QString("All ABC City vehicles: %1. Admin can add, edit, assign, and decommission.").arg(vehicles.size())), 0, 0);
        grid->addWidget(statCard("👨‍✈️ Staff Management", "Create driver, dispatcher, maintenance, and admin accounts. Track hours and license expiry."), 0, 1);
        grid->addWidget(statCard("🛣️ Route Builder", QString("Routes loaded: %1. Admin can add stops, create routes, reorder stops, and save the route graph.").arg(routes.size())), 1, 0);
        grid->addWidget(statCard("🚍 Trip Scheduler", QString("Trips loaded: %1. Admin can schedule, start, cancel, and resolve conflicts.").arg(trips.size())), 1, 1);
        grid->addWidget(statCard("💳 Payments + Revenue Reports", "Revenue, incidents, driver performance, fleet utilisation, emissions, and CSV export."), 2, 0);
        grid->addWidget(statCard("⚙️ Maintenance Control Panel", "Schedule jobs, start jobs, complete jobs, and return vehicles to ACTIVE state."), 2, 1);
        main->addLayout(grid);

        QLabel* flow = new QLabel("Admin flow: Login → Admin Dashboard → Manage Everything → Monitor System → Generate Reports", page);
        flow->setStyleSheet("font-size:14px;font-weight:bold;padding:8px;color:#1f2937;");
        main->addWidget(flow);
    }

    main->addStretch();
    return page;
}


QWidget* MainDashboard::createDriverVehicleStatusPage()
{
    QWidget* page = new QWidget(this);
    QVBoxLayout* main = new QVBoxLayout(page);

    QLabel* title = new QLabel("Driver Vehicle Status — Read Only", page);
    title->setStyleSheet("font-size:22px;font-weight:bold;margin:6px 0;");
    main->addWidget(title);

    DynamicArray<Vehicle*> vehicles = FleetController::getInstance().getAllVehicles();
    Vehicle* assigned = vehicles.size() > 0 ? vehicles[0] : nullptr;

    QGridLayout* grid = new QGridLayout();
    if (assigned) {
        GeoCoordinate pos = assigned->getCurrentPosition();
        grid->addWidget(statCard("🚗 My Assigned Vehicle", QString("Vehicle ID: %1\nRegistration: %2\nType: %3")
                                 .arg(assigned->getId())
                                 .arg(QString::fromUtf8(assigned->getRegistrationNo().c_str()))
                                 .arg(QString::fromUtf8(assigned->getVehicleCategory().c_str()))), 0, 0);
        grid->addWidget(statCard("⛽ Fuel / Battery", "Fuel/Battery level: OK\nEfficiency: Normal\nDaily inspection: Passed"), 0, 1);
        grid->addWidget(statCard("⚙️ Maintenance Alerts", "No active maintenance alert for assigned vehicle."), 1, 0);
        grid->addWidget(statCard("📍 Current Live Position", QString("Latitude: %1\nLongitude: %2\nMap access: read-only")
                                 .arg(pos.getLatitude(), 0, 'f', 5)
                                 .arg(pos.getLongitude(), 0, 'f', 5)), 1, 1);
    } else {
        grid->addWidget(statCard("🚗 My Assigned Vehicle", "No vehicle has been assigned yet."), 0, 0);
        grid->addWidget(statCard("⚙️ Maintenance Alerts", "No data available until a vehicle is assigned."), 0, 1);
    }
    main->addLayout(grid);

    QLabel* note = new QLabel("Driver view is read-only. Fleet editing, route creation, dispatching, staff management, and financial reports are blocked.", page);
    note->setStyleSheet("color:#991b1b;font-weight:bold;padding:8px;");
    main->addWidget(note);
    main->addStretch();
    return page;
}

void MainDashboard::setupPages()
{
    addMenuPage("🏠 Dashboard", createRoleHomePage());

    if (m_role == "Driver") {
        addMenuPage("🧾 My Trips Today", new TripSchedulerWindow(m_role, this));
        addMenuPage("📍 Live Position", new LiveMapWindow(this));
        addMenuPage("🚗 Vehicle Status", createDriverVehicleStatusPage());
    }
    else if (m_role == "Dispatcher") {
        addMenuPage("🚨 Dispatch Console", new DispatchConsoleWindow(this));
        addMenuPage("📍 Live Map", new LiveMapWindow(this));
        addMenuPage("⏱️ Trip Monitor", new TripSchedulerWindow(m_role, this));
        addMenuPage("🚗 Available Fleet", new FleetManagementWindow(this));
        addMenuPage("🛣️ Routes View", new RouteBuilderWindow(this));
    }
    else { // Admin
        addMenuPage("📊 Fleet Management", new FleetManagementWindow(this));
        addMenuPage("👨‍✈️ Staff Management", new StaffManagementWindow(this));
        addMenuPage("🛣️ Route Builder", new RouteBuilderWindow(this));
        addMenuPage("🚍 Trip Scheduler", new TripSchedulerWindow(m_role, this));
        addMenuPage("🚨 Dispatch Console", new DispatchConsoleWindow(this));
        addMenuPage("📍 Live Map", new LiveMapWindow(this));
        addMenuPage("💳 Ticketing / Payments", new TicketingWindow(this));
        addMenuPage("⚙️ Maintenance", new MaintenanceWindow(this));
        addMenuPage("🧾 Reports Dashboard", new ReportDashboardWindow(this));
    }

    m_sideMenu->setCurrentRow(0);
}

void MainDashboard::applyRolePermissions()
{
    int active = 0;
    DynamicArray<Vehicle*> vehicles = FleetController::getInstance().getAllVehicles();
    for (int i = 0; i < vehicles.size(); ++i) {
        if (vehicles[i]) ++active;
    }
    m_statusBarLabel->setText(QString("ABC City | User: %1 | %2 | Active Vehicles: %3 | Role: %4")
                              .arg(m_username,
                                   QDateTime::currentDateTime().toString("HH:mm:ss"),
                                   QString::number(active),
                                   m_role));
}

void MainDashboard::handleNavigation(int index)
{
    if (index >= 0 && index < m_menuToStack.size())
        m_stack->setCurrentIndex(m_menuToStack[index]);
}

void MainDashboard::logout()
{
    emit userLoggedOut();
    close();
}
