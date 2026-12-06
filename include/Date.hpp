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
        Date(int d, int m, int y): day(d), month(m), year(y) {
            if(!isValidDate(d, m, y)) {
                throw std::invalid_argument("Invalid date");
            }
        } 


        int getDay() const {return day; }
        int getMonth() const {return month; }
        int getYear() const {return year; }

        bool operator<(const Date& other) const;
        bool operator==(const Date& other) const;
        bool operator<=(const Date& other) const;

        long long daysBetween(const Date& other) const;

        std::string toString() const;

};