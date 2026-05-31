#pragma once

#include <iostream>
#include <string>

class CustomDate {
private:
    int day;
    int month;
    int year;

    bool isValidDate(int d, int m, int y) const;

public:
    CustomDate();
    CustomDate(int d, int m, int y);

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    void setDate(int d, int m, int y);

    // Core required methods
    bool isLeapYear(int y) const;
    int getDayOfWeek() const;
    bool isWeekend() const;

    void addDays(int days);
    void addMonths(int months);

    std::string toString() const;
    static CustomDate today();

    static CustomDate fromString(const std::string& str);

    // Operator overloads
    int operator-(const CustomDate& other) const;   // day difference
    CustomDate operator+(int days) const;
    CustomDate& operator++();   // prefix
    CustomDate operator++(int);  // postfix

    bool operator==(const CustomDate& other) const;
    bool operator!=(const CustomDate& other) const;
    bool operator<(const CustomDate& other) const;
    bool operator<=(const CustomDate& other) const;
    bool operator>(const CustomDate& other) const;
    bool operator>=(const CustomDate& other) const;

    friend std::ostream& operator<<(std::ostream& os, const CustomDate& d);
    friend std::istream& operator>>(std::istream& is, CustomDate& d);
};