#include "HotelManager.hpp"
#include <iostream>
#include "BookingException.hpp"


Room* HotelManager::findRoom(int num) const {
    for(const auto& room : rooms) {
        if(room->getRoomNumber() == num) {
            return room.get();
        }
    }
    return nullptr;
}

void HotelManager::addRoom(RoomType type, int num, int cap, double price) {
    if(findRoom(num)) {
        throw BookingException("Room is already busy");
    }
    auto room = RoomFactory::createRoom(type, num, cap, price);
    rooms.push_back(std::move(room));
}