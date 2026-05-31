#include "gui/LoginWindow.h"
#include "controllers/AuthController.h"

// Exceptions (Level 3 ONLY)
#include "exceptions/EmptyStringException.h"
#include "exceptions/UnauthorisedAccessException.h"

#include <QVBoxLayout>
#include <QMessageBox>

LoginWindow::LoginWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("SmartTransit EMS - Login");
    resize(350, 220);

    // UI Elements
    m_username = new QLineEdit(this);
    m_password = new QLineEdit(this);
    m_roleSelector = new QComboBox(this);
    m_loginBtn = new QPushButton("Login", this);
    m_statusLabel = new QLabel(this);

    m_password->setEchoMode(QLineEdit::Password);

    // Roles
    m_roleSelector->addItem("Admin");
    m_roleSelector->addItem("Driver");
    m_roleSelector->addItem("Dispatcher");

    // Layout
    auto* layout = new QVBoxLayout(this);

    layout->addWidget(new QLabel("Username"));
    layout->addWidget(m_username);

    layout->addWidget(new QLabel("Password"));
    layout->addWidget(m_password);

    layout->addWidget(new QLabel("Role"));
    layout->addWidget(m_roleSelector);

    layout->addWidget(m_loginBtn);
    layout->addWidget(m_statusLabel);

    // Signal-slot
    connect(m_loginBtn, &QPushButton::clicked,
            this, &LoginWindow::handleLogin);
}

LoginWindow::~LoginWindow()
{
}
void LoginWindow::handleLogin()
{
    try
    {
        QString username = m_username->text();
        QString password = m_password->text();
        QString role = m_roleSelector->currentText();

        AuthController& auth = AuthController::getInstance();

        auth.login(
            username.toStdString(),
            password.toStdString(),
            role.toStdString()
            );

        m_statusLabel->setText("Login successful!");

        emit loginSuccess(role, username);
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Login Failed", e.what());
    }
}