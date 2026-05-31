// FleetManagementWindow.cpp
// Fixed: uses only getters that actually exist in Vehicle.h:
//   getRegistrationNo(), getVehicleCategory(),
//   getPassengerCapacity(), getCurrentPassengers(),
//   getCurrentPosition().toString()
// Removed: getMake(), getModel(), getFuelType(), getStatus()
//   because Vehicle.h has no public getters for those fields.
#include "gui/FleetManagementWindow.h"
#include "controllers/FleetController.h"
#include "entities/Vehicle.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialog>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QHeaderView>
#include <QMessageBox>

#include "entities/CityBus.h"
#include "entities/MetroTrain.h"
#include "entities/RideHailCar.h"
#include "entities/FreightTruck.h"
#include "entities/ElectricScooter.h"
#include "utilities/GeoCoordinate.h"
#include "controllers/AuthController.h"

FleetManagementWindow::FleetManagementWindow(QWidget* parent)
    : QWidget(parent)
{
    setupUI(); 

    // inside constructor
    if (!AuthController::getInstance().isAdmin()) {
        m_addBtn->setEnabled(false);
        m_removeBtn->setEnabled(false);
    }
    try {
        FleetController::getInstance().loadFleet();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Load Warning", e.what());
    }
    refreshTable();
}

void FleetManagementWindow::setupUI()
{
    QVBoxLayout* main = new QVBoxLayout(this);

    // ── Top bar ──────────────────────────────────────────────
    QHBoxLayout* topBar = new QHBoxLayout();

    m_searchBox = new QLineEdit(this);
    m_searchBox->setPlaceholderText("Search registration…");

    m_filterType = new QComboBox(this);
    m_filterType->addItem("All Types");
    m_filterType->addItem("CityBus");
    m_filterType->addItem("MetroTrain");
    m_filterType->addItem("RideHailCar");
    m_filterType->addItem("FreightTruck");
    m_filterType->addItem("ElectricScooter");

    m_refreshBtn = new QPushButton("Refresh", this);
    m_addBtn     = new QPushButton("Add Vehicle", this);
    m_removeBtn  = new QPushButton("Remove", this);

    topBar->addWidget(m_searchBox, 2);
    topBar->addWidget(m_filterType, 1);
    topBar->addStretch();
    topBar->addWidget(m_refreshBtn);
    topBar->addWidget(m_addBtn);
    topBar->addWidget(m_removeBtn);

    // ── Table
    m_table = new QTableWidget(this);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({
        "ID", "Registration", "Type", "Capacity", "Position"
    });
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSortingEnabled(true);

    m_countLabel = new QLabel("Vehicles: 0", this);

    main->addLayout(topBar);
    main->addWidget(m_table);
    main->addWidget(m_countLabel);

    connect(m_refreshBtn, &QPushButton::clicked,
            this, &FleetManagementWindow::refreshTable);
    connect(m_addBtn,     &QPushButton::clicked,
            this, &FleetManagementWindow::onAddVehicle);
    connect(m_removeBtn,  &QPushButton::clicked,
            this, &FleetManagementWindow::onRemoveVehicle);
    connect(m_searchBox,  &QLineEdit::textChanged,
            this, &FleetManagementWindow::onFilterChanged);
    connect(m_filterType,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FleetManagementWindow::onFilterChanged);
}

void FleetManagementWindow::refreshTable()
{
    m_table->setSortingEnabled(false);
    m_table->setRowCount(0);

    DynamicArray<Vehicle*> vehicles =
        FleetController::getInstance().getAllVehicles();

    for (int i = 0; i < vehicles.size(); ++i) {
        Vehicle* v = vehicles[i];
        if (!v) continue;
        int row = m_table->rowCount();
        m_table->insertRow(row);
        populateRow(row, v);
    }

    m_countLabel->setText(
        QString("Vehicles: %1").arg(m_table->rowCount()));
    m_table->setSortingEnabled(true);
}

void FleetManagementWindow::populateRow(int row, Vehicle* v)
{
    // Col 0 — Entity ID (from Entity base)
    m_table->setItem(row, 0,
                     new QTableWidgetItem(QString::number(v->getId())));

    // Col 1 — Registration number
    m_table->setItem(row, 1,
                     new QTableWidgetItem(
                         QString::fromUtf8(v->getRegistrationNo().c_str())));

    // Col 2 — Vehicle category (pure virtual → correct subclass string)
    m_table->setItem(row, 2,
                     new QTableWidgetItem(
                         QString::fromUtf8(v->getVehicleCategory().c_str())));

    // Col 3 — Passenger capacity
    m_table->setItem(row, 3,
                     new QTableWidgetItem(
                         QString::number(v->getPassengerCapacity())));

    // Col 4 — Current GPS position via GeoCoordinate::toString()
    m_table->setItem(row, 4,
                     new QTableWidgetItem(
                         QString::fromUtf8(
                             v->getCurrentPosition().toString().c_str())));
}

void FleetManagementWindow::onAddVehicle()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Add Vehicle");
    dialog.setMinimumWidth(380);

    QVBoxLayout* main = new QVBoxLayout(&dialog);
    QFormLayout* form = new QFormLayout();

    QComboBox* typeBox = new QComboBox(&dialog);
    typeBox->addItems({"CityBus", "MetroTrain", "RideHailCar", "FreightTruck", "ElectricScooter"});

    QLineEdit* regEdit = new QLineEdit(&dialog);
    regEdit->setPlaceholderText("ABC-123");

    QLineEdit* makeEdit = new QLineEdit(&dialog);
    makeEdit->setPlaceholderText("Toyota / Volvo / Tesla");

    QLineEdit* modelEdit = new QLineEdit(&dialog);
    modelEdit->setPlaceholderText("Model name");

    QSpinBox* capacitySpin = new QSpinBox(&dialog);
    capacitySpin->setRange(1, 5000);
    capacitySpin->setValue(40);

    QDoubleSpinBox* latSpin = new QDoubleSpinBox(&dialog);
    latSpin->setRange(-90.0, 90.0);
    latSpin->setDecimals(6);
    latSpin->setValue(33.6844);

    QDoubleSpinBox* lonSpin = new QDoubleSpinBox(&dialog);
    lonSpin->setRange(-180.0, 180.0);
    lonSpin->setDecimals(6);
    lonSpin->setValue(73.0479);

    form->addRow("Vehicle Type", typeBox);
    form->addRow("Registration No", regEdit);
    form->addRow("Make", makeEdit);
    form->addRow("Model", modelEdit);
    form->addRow("Passenger Capacity", capacitySpin);
    form->addRow("Latitude", latSpin);
    form->addRow("Longitude", lonSpin);
    main->addLayout(form);

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    main->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted)
        return;

    const QString reg = regEdit->text().trimmed();
    if (reg.isEmpty()) {
        QMessageBox::warning(this, "Missing Registration", "Please enter a registration number.");
        return;
    }

    try {
        Vehicle* vehicle = nullptr;
        const QString type = typeBox->currentText();

        if (type == "CityBus") vehicle = new CityBus();
        else if (type == "MetroTrain") vehicle = new MetroTrain();
        else if (type == "RideHailCar") vehicle = new RideHailCar();
        else if (type == "FreightTruck") vehicle = new FreightTruck();
        else if (type == "ElectricScooter") vehicle = new ElectricScooter();

        if (!vehicle) {
            QMessageBox::critical(this, "Error", "Unable to create selected vehicle type.");
            return;
        }

        vehicle->configureBasicInfo(
            CustomString(reg.toUtf8().constData()),
            CustomString(makeEdit->text().trimmed().toUtf8().constData()),
            CustomString(modelEdit->text().trimmed().toUtf8().constData()),
            capacitySpin->value(),
            GeoCoordinate(latSpin->value(), lonSpin->value())
        );

        FleetController::getInstance().addVehicle(vehicle);
        FleetController::getInstance().saveFleet();
        refreshTable();

        QMessageBox::information(this, "Vehicle Added", "Vehicle added and saved successfully.");
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void FleetManagementWindow::onRemoveVehicle()
{
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No Selection",
                             "Please select a vehicle row first.");
        return;
    }

    int vehicleId = m_table->item(row, 0)->text().toInt();

    if (QMessageBox::question(this, "Confirm",
                              QString("Remove vehicle ID %1?").arg(vehicleId),
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes)
    {
        try {
            FleetController::getInstance().removeVehicle(vehicleId);
            FleetController::getInstance().saveFleet();
            refreshTable();
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", e.what());
        }
    }
}

void FleetManagementWindow::onFilterChanged()
{
    QString search = m_searchBox->text().toLower();
    QString type   = m_filterType->currentText();

    for (int row = 0; row < m_table->rowCount(); ++row) {
        bool matchSearch = search.isEmpty() ||
                           m_table->item(row, 1)->text().toLower().contains(search);
        bool matchType = (type == "All Types") ||
                         m_table->item(row, 2)->text() == type;
        m_table->setRowHidden(row, !(matchSearch && matchType));
    }
}