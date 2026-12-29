#pragma once 
#include "Room.hpp"

class StandardRoom : public Room {
    bool hasBalcony;
    static constexpr double BALCONY_PER_NIGHT = 5.0;
    public :
        StandardRoom(int num, int cap, double price, bool balcony) : Room(num, cap, price), hasBalcony(balcony) {}

        double calculatePrice(int nights) const override;
        std::string getTypeName() const override {return "Standard"; }
        void printDetails() const override;
        int getExtra() const override { return hasBalcony; }
};