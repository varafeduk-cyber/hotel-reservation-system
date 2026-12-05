#include "Date.hpp"
#include <iomanip>
#include <sstream>
#include <stdexcept>

//if zwraca bool, dlatego moge nie pisac za duzo tych return
bool Date::isLeapYear(int y) {
    if((y % 4 == 0 && y % 100 !=0) || (y % 400 == 0)){
        return true;
    }
    return false;
}

int Date::daysInMonth(int m, int y) {
    switch(m){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12: 
            return 31;
        case 4: case 6: case 9: case 11: 
            return 30;
        case 2:
            if(isLeapYear(y)) {
                return 29;
            }
            return 28;
        default:
            return 0;
    } 
}

bool Date::isValidDate(int d, int m, int y) {
    if (y < 1 || m < 1 || m > 12) {
        return false;
    }
    int maxDays = daysInMonth(m, y);
    if(d > maxDays || d < 1) {
        return false;
    }
    return true;
}
//RAZOBRAT
long long Date::toDays() const {
    long long y = year;
    long long m = month;
    if (m <= 2) {
        y -= 1;
        m += 12;
    }
    long long era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = static_cast<unsigned>(y - era * 400);
    unsigned doy = (153 * (static_cast<unsigned>(m) - 3) + 2) / 5 + static_cast<unsigned>(day) - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<long long>(doe) - 719468;
}

Date::Date(int d, int m, int y): day(d), month(m), year(y){
    if(!isValidDate(d, m, y)) {
        throw std::invalid_argument("Invalid date");
    }
}

int Date::getDay() const {
    return day;
}

int Date::getMonth() const {
    return month;
}

int Date::getYear() const {
    return year;
}

bool Date::operator<(const Date& other) const {
    return this->toDays() < other.toDays();
}

bool Date::operator==(const Date& other) const {
    return this->toDays() == other.toDays();
}

bool Date::operator<=(const Date& other) const {
    return (*this < other) || (*this == other);
}

long long Date::daysBetween(const Date& other) const {
    return other.toDays() - this->toDays();
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << day << '.'
        << std::setw(2) << month << '.'
        <<std::setw(4) << year;
    return oss.str();
}