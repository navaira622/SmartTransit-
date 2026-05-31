#pragma once
#include <iostream>
#include <QDebug>
#include <cstring>

class CustomString {
private:
    char* data;
    int len;
    void copyFrom(const char* str);
public:
    CustomString();
    CustomString(const char* str);
    CustomString(const CustomString& other);
    CustomString(CustomString&& other) noexcept;
    ~CustomString();

    CustomString& operator=(const CustomString& other);
    CustomString& operator=(CustomString&& other) noexcept;
    CustomString operator+(const CustomString& other) const;
    CustomString operator+(const char* str) const;
    friend CustomString operator+(const char* lhs, const CustomString& rhs);
    CustomString& operator+=(const CustomString& other);
    bool operator==(const CustomString& other) const;
    bool operator!=(const CustomString& other) const;
    bool operator<(const CustomString& other) const;
    bool operator>(const CustomString& other) const;
    bool operator<=(const CustomString& other) const;
    bool operator>=(const CustomString& other) const;
    char& operator[](int index);
    const char& operator[](int index) const;

    int length() const;
    bool isEmpty() const;
    const char* c_str() const;
    void toUpperCase();
    void toLowerCase();
    void trim();
    CustomString substring(int start, int count) const;
    int find(const CustomString& needle) const;
    CustomString replace(const CustomString& from, const CustomString& to) const;
    bool contains(const CustomString& needle) const;
    bool startsWith(const CustomString& prefix) const;
    bool endsWith(const CustomString& suffix) const;
    int toInt() const;
    double toDouble() const;

    friend std::ostream& operator<<(std::ostream& out, const CustomString& str);
    friend std::istream& operator>>(std::istream& in, CustomString& str);
    friend QDebug operator<<(QDebug debug, const CustomString& str);
};
