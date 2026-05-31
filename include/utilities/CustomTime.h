#pragma once

#include <iostream>
#include <string>

class CustomTime {
private:
    int hour;
    int minute;
    int second;

    void validate();

public:
    CustomTime();
    CustomTime(int h, int m, int s);
    CustomTime(const CustomTime& other) = default;

    // Operators
    CustomTime& operator=(const CustomTime& other);

    CustomTime operator+(int seconds) const;
    CustomTime& operator+=(int seconds);

    CustomTime& operator++();   // prefix

    bool operator==(const CustomTime& other) const;
    bool operator<(const CustomTime& other) const;
    bool operator>(const CustomTime& other) const;

    // Difference in seconds
    int operator-(const CustomTime& other) const;

    // Methods
    std::string toString24h() const;
    std::string toString12h() const;

    void addMinutes(int mins);

    static CustomTime now();

    static CustomTime fromString(const std::string& str);

    friend std::ostream& operator<<(std::ostream& os, const CustomTime& t);
};