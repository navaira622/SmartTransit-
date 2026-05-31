#pragma once

#include <QWidget>
#include <QString>
#include <QVector>

class QListWidget;
class QStackedWidget;
class QPushButton;
class QLabel;

class MainDashboard : public QWidget
{
    Q_OBJECT

private:
    QString m_role;
    QString m_username;

    QListWidget* m_sideMenu;
    QStackedWidget* m_stack;

    QLabel* m_headerLabel;
    QLabel* m_statusBarLabel;
    QPushButton* m_logoutButton;
    QVector<int> m_menuToStack;

    void setupUI();
    void setupPages();
    void applyRolePermissions();
    QWidget* createRoleHomePage();
    QWidget* createDriverVehicleStatusPage();
    void addMenuPage(const QString& title, QWidget* page);

signals:
    void userLoggedOut();

private slots:
    void handleNavigation(int index);
    void logout();

public:
    explicit MainDashboard(const QString& role,
                           const QString& username,
                           QWidget *parent = nullptr);
};
