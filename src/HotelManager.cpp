#include "HotelManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include "BookingException.hpp"


Room* HotelManager::findRoom(int num) const {
    for(const auto& room : rooms) {
        if(room->getRoomNumber() == num) {
            return room.get();
        }
    }
    return nullptr;
}

void HotelManager::addRoom(RoomType type, int num, int cap, double price, const RoomOptions& opts) {
    if(findRoom(num)) {
        throw BookingException("Room already exists");
    }
    auto room = RoomFactory::createRoom(type, num, cap, price, opts);
    rooms.push_back(std::move(room));
}

int HotelManager::addGuest(const std::string& name, const std::string& contact) {
    int id = static_cast<int>(guests.size()) + 1;
    guests.push_back(Guest(id, name, contact));
    return id;
}

bool HotelManager::isRoomAvailable(int num, const Date& in, const Date& out) const {
    for (const auto& booking : bookings) {
        if (booking.getRoomNumber() == num && booking.isActive() && booking.overlaps(in, out)) {
            return false;
        }
    }
    return true;
}

std::vector<Room*> HotelManager::findAvailableRooms(const Date& in, const Date& out) const {
    std::vector<Room*> result;
    for (const auto& room : rooms) {
        if(isRoomAvailable(room->getRoomNumber(), in, out)) {
            result.push_back(room.get());
        }
    }
    return result;
}

int HotelManager::createBooking(int guestId, int roomNum, const Date& in, const Date& out) {
    if (!(in < out)) {throw BookingException("Incorrect checkIn and checkOut data"); }
    Room* room = findRoom(roomNum);
    if (!room) {throw BookingException("This room doesn't exist"); }
    if (!isRoomAvailable(roomNum, in, out)) {throw BookingException("This room isn't available"); }
    if (guestId > static_cast<int>(guests.size()) || guestId <= 0) {throw BookingException("GuestId can't exist"); }
    int nights = static_cast<int>(in.daysBetween(out));
    double totalPrice = room->calculatePrice(nights);
    int bookingId = static_cast<int>(bookings.size()) + 1;
    bookings.push_back(Booking(bookingId, roomNum, guestId, in, out, totalPrice, true));
    return bookingId;
}

bool HotelManager::cancelBooking(int bookingId) {
    for (auto& booking : bookings) {
        if (bookingId == booking.getBookingId()) {
            if (booking.isActive()) {
                booking.cancel();
                return true;
            }
            else {
                return false;
            }
        }
    }
    return false;
}

void HotelManager::saveToFile() const {
    std::ofstream file("rooms.txt");
    if(!file.is_open()) {
        std::cout << "Can't open the file\n";
        return;
    }
    for (const auto& room : rooms) {
        file << room->getTypeName() << ';' << room->getRoomNumber() << ';' << room->getCapacity() << ';' << room->getBasePricePerNight() << ';' << room->getExtra() << '\n';
    }
    std::ofstream guestFile("guests.txt");
    if(!file.is_open()) {
        std::cout << "Can't open the file\n";
        return;
    }
    for (const auto& guest : guests) {
        guestFile << guest.getId() << ';' << guest.getName() << ';' << guest.getContact() << '\n';
    }
    std::ofstream bookingFile("bookings.txt");
    if(!file.is_open()) {
        std::cout << "Can't open the file\n";
        return;
    }
    for (const auto& booking : bookings) {
        bookingFile << booking.getBookingId() << ';' << booking.getRoomNumber() << ';' << booking.getGuestId() << ';'
                    << booking.getCheckIn().toString() << ';' << booking.getCheckOut().toString() << ';' << booking.getTotalPrice() 
                    << ';' << booking.isActive() << '\n';
    }
}

