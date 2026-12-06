#include "StandardRoom.hpp"
#include <iostream>

double StandardRoom::calculatePrice(int nights) const {
            double total = basePricePerNight * nights;
            if (hasBalcony) total += BALCONY_PER_NIGHT * nights;
            return total;
}

void StandardRoom::printDetails() const {
            Room::printDetails();
            std::cout << ", balcony: " << (hasBalcony ? "yes" : "no") << std::endl;
}