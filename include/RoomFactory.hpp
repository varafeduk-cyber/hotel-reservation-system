#pragma once 
#include <memory>
#include <stdexcept>
#include <string>
#include "Room.hpp"
#include "StandardRoom.hpp"
#include "DeluxeRoom.hpp"
#include "Suite.hpp"


enum class RoomType {Standard, Deluxe, Suite};

struct RoomOptions{
    bool balcony = false;
    int breakfastDays = 0;
    bool jacuzzi = false;
};

class RoomFactory{
    public:
        static std::unique_ptr<Room> createRoom(RoomType type, int num, int cap, double price, const RoomOptions& opts = {});
        static std::unique_ptr<Room> createRoom(const std::string& type, int num, int cap, double price, const RoomOptions& opts = {});
};

