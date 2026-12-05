#pragma once

#include <stdexcept>
#include <string>

class Date {
    private: 
        int day;
        int month;
        int year;

        static bool isLeapYear(int y);
        static int daysInMonth(int m, int y);
        static bool isValidDate(int d, int m, int y);

        long long toDays() const;

    public:
        Date(int day, int month, int year);

        int getDay() const;
        int getMonth() const;
        int getYear() const;

        bool operator<(const Date& other) const;
        bool operator==(const Date& other) const;
        bool operator<=(const Date& other) const;

        long long daysBetween(const Date& other) const;

        std::string toString() const;

};