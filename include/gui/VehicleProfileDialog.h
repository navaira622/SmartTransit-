#pragma once

#include <QDialog>

class QTabWidget;
class QLabel;

class VehicleProfileDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VehicleProfileDialog(QWidget *parent = nullptr);
    ~VehicleProfileDialog();

private:
    QTabWidget* m_tabs;
    QLabel* m_details;
};