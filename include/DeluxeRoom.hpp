#pragma once 
#include "Room.hpp"
#include <stdexcept>

class DeluxeRoom : public Room {
    int breakfastDays;
    static constexpr double BREAKFAST_PER_NIGHT = 15.0;
    public: 
        DeluxeRoom(int num, int cap, double price, int breakfast) : Room(num, cap, price), breakfastDays(breakfast) {
            if (breakfast < 0 )
                throw std::invalid_argument("Breakfast days can not be negative");
        }

        double calculatePrice(int nights) const override;
        void printDetails() const override;
        std::string getTypeName() const override {return "Deluxe"; }
        int getExtra() const override { return breakfastDays; }
};