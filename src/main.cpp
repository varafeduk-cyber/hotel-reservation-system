#include <iostream>
#include <vector>
#include <memory>
#include "StandardRoom.hpp"
#include "DeluxeRoom.hpp"
#include "Suite.hpp"

int main() {
    std::vector<std::unique_ptr<Room>> rooms;
    rooms.push_back(std::make_unique<StandardRoom>(101, 2, 50.0, true));
    rooms.push_back(std::make_unique<DeluxeRoom>(201, 3, 90.0, 2));
    rooms.push_back(std::make_unique<Suite>(301, 4, 150.0, true));

    for (int nights : {3, 7, 14}) {
        std::cout << "=== " << nights << " nights ===\n";
        for (const auto& r : rooms) {
            r->printDetails();
            std::cout << " -> " << r->calculatePrice(nights) << " €\n";
        }
    }


    return 0;
}