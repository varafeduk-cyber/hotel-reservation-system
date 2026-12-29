#pragma once 
#include "Room.hpp"

class Suite : public Room {
    bool hasJacuzzi;
    static constexpr double JACUZZI_PER_NIGHT = 20.0;
    public:
        Suite(int num, int cap, double price, bool jacuzzi) : Room(num, cap, price), hasJacuzzi(jacuzzi) {}

        double calculatePrice(int nights) const override;
        void printDetails() const override;
        std::string getTypeName() const override {return "Suite"; }
        int getExtra() const override { return hasJacuzzi; }
};