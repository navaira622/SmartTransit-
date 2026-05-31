// FleetManagementWindow.h — FIXED
#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>

class FleetManagementWindow : public QWidget
{
    Q_OBJECT

public:
    explicit FleetManagementWindow(QWidget* parent = nullptr);

private slots:
    void refreshTable();          // reload from FleetController
    void onAddVehicle();
    void onRemoveVehicle();
    void onFilterChanged();

private:
    void setupUI();
    void populateRow(int row, class Vehicle* v);

    QTableWidget*  m_table;
    QPushButton*   m_addBtn;
    QPushButton*   m_removeBtn;
    QPushButton*   m_refreshBtn;
    QComboBox*     m_filterType;
    QLineEdit*     m_searchBox;
    QLabel*        m_countLabel;
};