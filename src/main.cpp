#include <iostream>
#include <vector>
#include <memory>
#include "StandardRoom.hpp"
#include "DeluxeRoom.hpp"
#include "Suite.hpp"
#include "HotelManager.hpp"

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
    HotelManager& hotel = HotelManager::getInstance();
    hotel.loadFromFile();


    for (int num : {101, 201, 301}) {
        Room* room = hotel.findRoom(num);
        if (room) {
            room->printDetails();
            std::cout << '\n';
        }
    }

    std::cout << "101 free: " << hotel.isRoomAvailable(101, Date(29, 12, 2026), Date(31, 12, 2026)) << '\n';
    std::cout << "201 free: " << hotel.isRoomAvailable(201, Date(30, 12, 2026), Date(2, 1, 2027)) << '\n';


    hotel.saveToFile();




    return 0;
}