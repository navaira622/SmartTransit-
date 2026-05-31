#include "entities/DisplayBoardNotifier.h"

void DisplayBoardNotifier::sendNotification(const CustomString& msg, int priority) {
    CustomString logEntry = "DISPLAY BOARD | P:";
    logEntry += CustomString(std::to_string(priority).c_str());
    logEntry += " | ";
    logEntry += msg;

    m_log.append(logEntry);
}