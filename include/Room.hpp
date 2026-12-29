#pragma once 

#include <stdexcept>
#include <string>

class Room {
    protected: 
        int roomNumber;
        int capacity;
        double basePricePerNight;

    public:
        Room(int num, int cap, double price): roomNumber(num), capacity(cap), basePricePerNight(price) {
            if (num <= 0) 
                throw std::invalid_argument("Room's number must be positive"); 
            if (cap <= 0)
                throw std::invalid_argument("The capacity must be positive");
            if (price < 0) 
                throw std::invalid_argument("The price can not be negative");
        }

        virtual ~Room() = default;
        
        int getRoomNumber() const {return roomNumber; }
        int getCapacity() const {return capacity; }
        double getBasePricePerNight() const {return basePricePerNight; }

        virtual void printDetails() const;
        virtual double calculatePrice(int nights) const = 0;
        virtual std::string getTypeName() const = 0; 
        virtual int getExtra() const = 0; 

};