#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>

class StaffManagementWindow : public QWidget
{
    Q_OBJECT
public:
    explicit StaffManagementWindow(QWidget *parent = nullptr);
    ~StaffManagementWindow();
private slots:
    void addDemoStaff();
private:
    QTableWidget* m_table;
    QPushButton* m_addBtn;
    QLabel* m_status;
    void loadStaff();
};
