#include "Room.hpp"
#include <iostream>

void Room::printDetails() const {
    std::cout << "Room #" << roomNumber
              << ", type: " << getTypeName()
              << ", capacity: " << capacity
              << ", base price per night: " << basePricePerNight << std::endl;
}