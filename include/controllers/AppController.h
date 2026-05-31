#pragma once

#include <QDebug>

class AppController
{
private:
    static AppController* instance;

    AppController();

public:
    // prevent copying
    AppController(const AppController&) = delete;
    AppController& operator=(const AppController&) = delete;

    static AppController& getInstance();

    void initialise();
};