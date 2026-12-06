#include "Suite.hpp"
#include <iostream>

double Suite::calculatePrice(int nights) const {
    double total = basePricePerNight * nights;
    if(hasJacuzzi) total += JACUZZI_PER_NIGHT * nights;
    if(nights >= 14) total *= 0.85;
    else if(nights >= 7) total *= 0.90;
    return total;
}

void Suite::printDetails() const {
    Room::printDetails();
    std::cout<< ", jacuzzi: " << (hasJacuzzi ? "yes" : "no") << std::endl;
}