#include "Room.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>

void Room::printDetails() const {
    std::cout << "Room #" << roomNumber
              << ", type: " << getTypeName()
              << ", capacity: " << capacity
              << ", base price per night: " << basePricePerNight;
}

