#include "gui/VehicleProfileDialog.h"

#include <QVBoxLayout>
#include <QTabWidget>
#include <QLabel>

VehicleProfileDialog::VehicleProfileDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Vehicle Profile");
    resize(500, 400);

    QVBoxLayout* layout = new QVBoxLayout(this);

    m_tabs = new QTabWidget(this);

    QWidget* detailsTab = new QWidget();
    QVBoxLayout* dLayout = new QVBoxLayout(detailsTab);

    m_details = new QLabel("Vehicle details, trip history, maintenance log and fuel log will be shown here.", this);
    dLayout->addWidget(m_details);

    m_tabs->addTab(detailsTab, "Details");
    m_tabs->addTab(new QWidget(), "Trips");
    m_tabs->addTab(new QWidget(), "Maintenance");

    layout->addWidget(m_tabs);
}

VehicleProfileDialog::~VehicleProfileDialog() = default;