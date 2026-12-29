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
    RoomOptions deluxeOpts;
    RoomOptions stanOpts;
    RoomOptions suitOpts;
    deluxeOpts.breakfastDays = 2;
    stanOpts.balcony = true;
    suitOpts.jacuzzi = false;
    hotel.addRoom(RoomType::Deluxe, 201, 3, 90.0, deluxeOpts);
    hotel.addRoom(RoomType::Standard, 101, 2, 40.0, stanOpts);
    hotel.addRoom(RoomType::Suite, 301, 4, 120.0, suitOpts);

    try {
        int guestId = hotel.addGuest("Victor", "victor@gmail.com");

        hotel.createBooking(guestId, 101, Date(29, 12, 2026), Date(31, 12, 2026));
        int secondBooking = hotel.createBooking(guestId, 201, Date(30, 12, 2026), Date(2, 1, 2027));

        hotel.cancelBooking(secondBooking);
        hotel.saveToFile();
        std::cout << "Saved\n";
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
    }




    return 0;
}