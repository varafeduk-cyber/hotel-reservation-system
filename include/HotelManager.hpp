#pragma once 
#include <string>
#include <memory>
#include <vector>
#include "Room.hpp"
#include "RoomFactory.hpp"
#include "Guest.hpp"
#include "Booking.hpp"
#include "Date.hpp"



class HotelManager {
    public: 
        static HotelManager& getInstance() {
            static HotelManager instance;
            return instance;
        }

        HotelManager(const HotelManager&) = delete;
        HotelManager& operator = (const HotelManager&) = delete;

        void addRoom(RoomType type, int num, int cap, double price, const RoomOptions& opts = {});
        int addGuest(const std::string& name, const std::string& contact);
        Room* findRoom(int num) const;
        bool isRoomAvailable(int num, const Date& in, const Date& out) const;
        std::vector<Room*> findAvailableRooms(const Date& in, const Date& out) const;
        int createBooking(int guestId, int roomNum, const Date& in, const Date& out);
        bool cancelBooking(int bookingId);
        void saveToFile() const;
        void loadFromFile();

        


    private: 
        HotelManager() = default;

        std::vector<std::unique_ptr<Room>> rooms;
        std::vector<Guest> guests;
        std::vector<Booking> bookings;
};