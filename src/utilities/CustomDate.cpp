#include "utilities/CustomDate.h"
#include <ctime>
#include <sstream>
#include <stdexcept>

CustomDate::CustomDate() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);

    day = now->tm_mday;
    month = now->tm_mon + 1;
    year = now->tm_year + 1900;
}

CustomDate::CustomDate(int d, int m, int y) {
    setDate(d, m, y);
}

bool CustomDate::isLeapYear(int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

bool CustomDate::isValidDate(int d, int m, int y) const {
    if (m < 1 || m > 12) return false;
    if (d < 1) return false;

    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if (m == 2 && isLeapYear(y))
        return d <= 29;

    return d <= daysInMonth[m - 1];
}

void CustomDate::setDate(int d, int m, int y) {
    if (!isValidDate(d, m, y)) {
        throw std::runtime_error("Invalid Date");
    }
    day = d;
    month = m;
    year = y;
}

int CustomDate::getDay() const { return day; }
int CustomDate::getMonth() const { return month; }
int CustomDate::getYear() const { return year; }

bool CustomDate::isWeekend() const {
    int d = getDayOfWeek();
    return (d == 0 || d == 6);
}

// Zeller-like simple approximation
int CustomDate::getDayOfWeek() const {
    int d = day, m = month, y = year;

    if (m < 3) {
        m += 12;
        y--;
    }

    int k = y % 100;
    int j = y / 100;

    int h = (d + 13*(m+1)/5 + k + k/4 + j/4 + 5*j) % 7;

    return h; // 0=Saturday ... 6=Friday
}

std::string CustomDate::toString() const {
    return std::to_string(day) + "/" +
           std::to_string(month) + "/" +
           std::to_string(year);
}

CustomDate CustomDate::fromString(const std::string& str) {
    int d, m, y;
    char c1, c2;

    std::stringstream ss(str);
    ss >> d >> c1 >> m >> c2 >> y;

    return CustomDate(d, m, y);
}

CustomDate CustomDate::today() {
    return CustomDate();
}

void CustomDate::addDays(int days) {
    day += days;

    while (!isValidDate(day, month, year)) {
        int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};

        if (month == 2 && isLeapYear(year))
            daysInMonth[1] = 29;

        if (day > daysInMonth[month - 1]) {
            day -= daysInMonth[month - 1];
            month++;

            if (month > 12) {
                month = 1;
                year++;
            }
        }
    }
}

void CustomDate::addMonths(int months) {
    int total = (year * 12 + (month - 1)) + months;
    year = total / 12;
    month = (total % 12) + 1;
    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && isLeapYear(year)) daysInMonth[1] = 29;
    if (day > daysInMonth[month - 1]) day = daysInMonth[month - 1];
}

// ---------------- Operators ----------------

static int serialDayNumber(int d, int m, int y) {
    if (m < 3) { y--; m += 12; }
    return 365*y + y/4 - y/100 + y/400 + (153*(m-3)+2)/5 + d - 1;
}

int CustomDate::operator-(const CustomDate& other) const {
    return serialDayNumber(day, month, year) -
           serialDayNumber(other.day, other.month, other.year);
}

CustomDate CustomDate::operator+(int days) const {
    CustomDate temp = *this;
    temp.addDays(days);
    return temp;
}

CustomDate& CustomDate::operator++() {
    addDays(1);
    return *this;
}

CustomDate CustomDate::operator++(int) {
    CustomDate temp = *this;
    addDays(1);
    return temp;
}

bool CustomDate::operator==(const CustomDate& other) const {
    return day == other.day &&
           month == other.month &&
           year == other.year;
}

bool CustomDate::operator!=(const CustomDate& other) const {
    return !(*this == other);
}

bool CustomDate::operator<(const CustomDate& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool CustomDate::operator<=(const CustomDate& other) const {
    return (*this < other || *this == other);
}

bool CustomDate::operator>(const CustomDate& other) const {
    return !(*this <= other);
}

bool CustomDate::operator>=(const CustomDate& other) const {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& os, const CustomDate& d) {
    os << d.toString();
    return os;
}

std::istream& operator>>(std::istream& is, CustomDate& d) {
    int dd, mm, yy;
    is >> dd >> mm >> yy;
    d.setDate(dd, mm, yy);
    return is;
}