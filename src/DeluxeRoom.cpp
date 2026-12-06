#include "DeluxeRoom.hpp"
#include <iostream>
#include <algorithm>

double DeluxeRoom::calculatePrice(int nights) const {
    int days = std::min(breakfastDays, nights);
    return basePricePerNight * nights + days * BREAKFAST_PER_NIGHT;
}

void DeluxeRoom::printDetails() const {
    Room::printDetails();
    std::cout << ", breakfast days: " << breakfastDays << std::endl;
}