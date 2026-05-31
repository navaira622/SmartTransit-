#pragma once

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QTimer>

class DispatchConsoleWindow : public QWidget
{
    Q_OBJECT   // MUST exist

public:
    explicit DispatchConsoleWindow(QWidget *parent = nullptr);

private:
    QListWidget* m_queueList;
    QPushButton* m_overrideBtn;
    QPushButton* m_refreshBtn;
    QPushButton* m_emergencyBtn;
    QLabel* m_statusLabel;
    QTimer* m_pollTimer;

private slots:
    void handleManualOverride();
    void handleEmergencyDispatch();
    void pollQueue();
    void loadDispatchQueue();
};