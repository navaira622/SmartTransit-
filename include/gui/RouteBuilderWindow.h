#pragma once

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QVector>

#include "entities/Stop.h"

class RouteBuilderWindow : public QWidget {
    Q_OBJECT

private:
    QListWidget* routeList;
    QListWidget* stopList;

    QPushButton* addRouteBtn;
    QPushButton* addBtn;
    QPushButton* removeBtn;
    QPushButton* calcBtn;

    QVector<Stop*> stops;

    void setupUI();
    void refreshRoutes();

private slots:
    void addRoute();
    void addStop();
    void removeStop();
    void calculateDistance();

public:
    explicit RouteBuilderWindow(QWidget* parent = nullptr);
    ~RouteBuilderWindow();
};
