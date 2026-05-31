#include "gui/StaffManagementWindow.h"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QTableWidgetItem>

StaffManagementWindow::StaffManagementWindow(QWidget *parent) : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    m_table = new QTableWidget(this);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"Employee ID", "Name", "Role", "Department", "License Status"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_addBtn = new QPushButton("Add Demo Staff", this);
    m_status = new QLabel("Staff roster ready", this);
    layout->addWidget(m_table);
    layout->addWidget(m_addBtn);
    layout->addWidget(m_status);
    connect(m_addBtn, &QPushButton::clicked, this, &StaffManagementWindow::addDemoStaff);
    loadStaff();
}
StaffManagementWindow::~StaffManagementWindow() = default;
void StaffManagementWindow::loadStaff()
{
    m_table->setRowCount(2);
    QStringList r1 = {"DRV-001", "Ahsan Khan", "Driver", "Operations", "Valid"};
    QStringList r2 = {"ADM-001", "Sara Ali", "Admin", "Control Room", "Valid"};
    for (int c=0;c<5;++c) { m_table->setItem(0,c,new QTableWidgetItem(r1[c])); m_table->setItem(1,c,new QTableWidgetItem(r2[c])); }
}
void StaffManagementWindow::addDemoStaff()
{
    int row = m_table->rowCount();
    m_table->insertRow(row);
    QStringList r = {QString("EMP-%1").arg(row+1,3,10,QChar('0')), "New Staff", "Conductor", "Ticketing", "Valid"};
    for (int c=0;c<5;++c) m_table->setItem(row,c,new QTableWidgetItem(r[c]));
    m_status->setText("Staff record added");
}
