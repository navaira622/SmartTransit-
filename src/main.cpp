#include <QApplication>
#include <QMessageBox>
#include <QFile>

#include "gui/LoginWindow.h"
#include "gui/MainDashboard.h"
#include "controllers/AppController.h"
#include "controllers/FileController.h"

int main(int argc, char *argv[])

{
    QApplication app(argc, argv);
    try
    {
        // ================= FILE SYSTEM INIT =================
        FileController& file = FileController::getInstance();
        file.setBasePath(CustomString("data/"));

        // 🔥 OPTIONAL: CLEAR OLD LOG EACH RUN (for clean debugging)
        QFile logFile("data/transit_log.txt");
        if (logFile.open(QIODevice::WriteOnly | QIODevice::Truncate))
        {
            logFile.close();
        }

        // ================= SESSION START =================
        file.logAction(
            CustomString("===== NEW SESSION STARTED ====="),
            CustomString("SYSTEM")
            );

        // ================= SYSTEM INIT =================
        AppController::getInstance().initialise();

        file.logAction(
            CustomString("APP START COMPLETE"),
            CustomString("SYSTEM")
            );

        // ================= LOGIN WINDOW =================
        LoginWindow login;
        login.show();

        QObject::connect(&login, &LoginWindow::loginSuccess,
                         [&](QString role, QString username)
                         {
                             login.hide();

                             // log login
                             FileController::getInstance().logAction(
                                 CustomString("LOGIN SUCCESS"),
                                 CustomString(role.toStdString().c_str())
                                 );

                             // open dashboard
                             MainDashboard* dashboard = new MainDashboard(role, username);
                             dashboard->show();
                         });

        return app.exec();
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(nullptr, "Critical Error", e.what());
        return 1;
    }
}
