// LiveMapWindow.h
#pragma once
#include <QWidget>
#include <QTimer>

class LiveMapWindow : public QWidget
{
    Q_OBJECT

public:
    explicit LiveMapWindow(QWidget* parent = nullptr);
    ~LiveMapWindow();

protected:
    // QPainter drawing happens here
    void paintEvent(QPaintEvent* event) override;

private slots:
    void refreshPositions();   // called every 5 s by m_timer

private:
    QTimer* m_timer;
    int m_tick;

    // Helper draw methods
    void drawBackground(class QPainter& p);
    void drawRoutes(class QPainter& p);
    void drawStops(class QPainter& p);
    void drawVehicles(class QPainter& p);
};