#pragma once

#include <string>

class AuthController
{
private:
    AuthController();
    static AuthController instance;

    bool m_loggedIn;
    std::string m_currentUser;
    std::string m_currentRole;

public:
    AuthController(const AuthController&) = delete;
    AuthController& operator=(const AuthController&) = delete;

    static AuthController& getInstance();

    bool isAdmin() const;

    void initialise();

    bool login(const std::string& username,
               const std::string& password,
               const std::string& role);

    void logout();

    bool isLoggedIn() const;
    std::string getCurrentUser() const;
    std::string getCurrentRole() const;
};