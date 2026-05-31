#include "controllers/AuthController.h"
#include <QDebug>

AuthController AuthController::instance;

AuthController::AuthController()
{
    m_loggedIn = false;
    qDebug() << "AuthController constructed";
}

AuthController& AuthController::getInstance()
{
    return instance;
}

void AuthController::initialise()
{
    qDebug() << "Auth system ready";
}

bool AuthController::login(const std::string& username,
                           const std::string& password,
                           const std::string& role)
{
    if (username.empty() || password.empty())
        throw std::invalid_argument("Empty credentials");

    // ===== Admin =====
    if (username == "admin" && password == "1234" && role == "Admin")
    {
        m_loggedIn = true;
        m_currentUser = username;
        m_currentRole = role;

        qDebug() << "Admin login success";
        return true;
    }

    // ===== Driver =====
    if (username == "driver" && password == "1234" && role == "Driver")
    {
        m_loggedIn = true;
        m_currentUser = username;
        m_currentRole = role;

        qDebug() << "Driver login success";
        return true;
    }

    // ===== Dispatcher =====
    if (username == "dispatcher" && password == "1234" && role == "Dispatcher")
    {
        m_loggedIn = true;
        m_currentUser = username;
        m_currentRole = role;

        qDebug() << "Dispatcher login success";
        return true;
    }

    m_loggedIn = false;
    throw std::runtime_error("Invalid username or password");
}

void AuthController::logout()
{
    m_loggedIn = false;
    m_currentUser.clear();
    m_currentRole.clear();
}

bool AuthController::isLoggedIn() const { return m_loggedIn; }
std::string AuthController::getCurrentUser() const { return m_currentUser; }
std::string AuthController::getCurrentRole() const { return m_currentRole; }
bool AuthController::isAdmin() const {
    return m_currentRole == "Admin";
}