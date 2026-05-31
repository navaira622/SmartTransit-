#include "utilities/CustomTime.h"
#include <iomanip>
#include <sstream>
#include <chrono>
#include <stdexcept>

CustomTime::CustomTime()
    : hour(0), minute(0), second(0) {}

CustomTime::CustomTime(int h, int m, int s)
    : hour(h), minute(m), second(s) {
    validate();
}

void CustomTime::validate() {
    if (hour < 0 || hour > 23 ||
        minute < 0 || minute > 59 ||
        second < 0 || second > 59) {
        throw std::invalid_argument("Invalid time: out of range");
    }
}

CustomTime& CustomTime::operator=(const CustomTime& other) {
    if (this != &other) {
        hour = other.hour;
        minute = other.minute;
        second = other.second;
    }
    return *this;
}

CustomTime CustomTime::operator+(int seconds) const {
    CustomTime temp = *this;
    temp += seconds;
    return temp;
}

CustomTime& CustomTime::operator+=(int seconds) {
    int total = hour * 3600 + minute * 60 + second + seconds;

    total = (total % 86400 + 86400) % 86400;

    hour = total / 3600;
    minute = (total % 3600) / 60;
    second = total % 60;

    return *this;
}

CustomTime& CustomTime::operator++() {
    *this += 1;
    return *this;
}

bool CustomTime::operator==(const CustomTime& other) const {
    return hour == other.hour &&
           minute == other.minute &&
           second == other.second;
}

bool CustomTime::operator<(const CustomTime& other) const {
    if (hour != other.hour) return hour < other.hour;
    if (minute != other.minute) return minute < other.minute;
    return second < other.second;
}

bool CustomTime::operator>(const CustomTime& other) const {
    return other < *this;
}

int CustomTime::operator-(const CustomTime& other) const {
    return (hour * 3600 + minute * 60 + second)
    - (other.hour * 3600 + other.minute * 60 + other.second);
}

std::string CustomTime::toString24h() const {
    std::ostringstream ss;
    ss << std::setfill('0')
       << std::setw(2) << hour << ":"
       << std::setw(2) << minute << ":"
       << std::setw(2) << second;
    return ss.str();
}

std::string CustomTime::toString12h() const {
    int h = hour % 12;
    if (h == 0) h = 12;

    std::string period = (hour >= 12) ? "PM" : "AM";

    std::ostringstream ss;
    ss << std::setfill('0')
       << std::setw(2) << h << ":"
       << std::setw(2) << minute << ":"
       << std::setw(2) << second
       << " " << period;

    return ss.str();
}

void CustomTime::addMinutes(int mins) {
    *this += mins * 60;
}

CustomTime CustomTime::now() {
    using namespace std::chrono;
    auto t = system_clock::to_time_t(system_clock::now());
    tm* local = std::localtime(&t);

    return CustomTime(local->tm_hour, local->tm_min, local->tm_sec);
}

CustomTime CustomTime::fromString(const std::string& str) {
    int h, m, s;
    char c1, c2;

    std::istringstream ss(str);
    ss >> h >> c1 >> m >> c2 >> s;

    return CustomTime(h, m, s);
}

std::ostream& operator<<(std::ostream& os, const CustomTime& t) {
    os << t.toString24h();
    return os;
}
