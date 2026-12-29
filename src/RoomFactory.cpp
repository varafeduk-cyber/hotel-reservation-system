#include "RoomFactory.hpp"

std::unique_ptr<Room> RoomFactory::createRoom(RoomType type, int num, int cap, double price, const RoomOptions& opts)  {
    switch(type) {
        case RoomType::Standard:
            return std::make_unique<StandardRoom>(num, cap, price, opts.balcony);
        case RoomType::Deluxe:
            return std::make_unique<DeluxeRoom>(num, cap, price, opts.breakfastDays);
        case RoomType::Suite:
            return std::make_unique<Suite>(num, cap, price, opts.jacuzzi);
        default:
            throw std::invalid_argument("Unknown room type");
    }
}

std::unique_ptr<Room> RoomFactory::createRoom(const std::string& type, int num, int cap, double price, const RoomOptions& opts) {
    if (type == "standard") return createRoom(RoomType::Standard, num, cap, price, opts);
    if (type == "deluxe") return createRoom(RoomType::Deluxe, num, cap, price, opts);
    if (type == "suite") return createRoom(RoomType::Suite, num, cap, price, opts);
    throw std::invalid_argument("Unknown room type: " + type);
}