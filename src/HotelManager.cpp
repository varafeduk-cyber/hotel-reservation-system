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
    if(!guestFile.is_open()) {
        std::cout << "Can't open the file\n";
        return;
    }
    for (const auto& guest : guests) {
        guestFile << guest.getId() << ';' << guest.getName() << ';' << guest.getContact() << '\n';
    }
    std::ofstream bookingFile("bookings.txt");
    if(!bookingFile.is_open()) {
        std::cout << "Can't open the file\n";
        return;
    }
    for (const auto& booking : bookings) {
        bookingFile << booking.getBookingId() << ';' << booking.getRoomNumber() << ';' << booking.getGuestId() << ';'
                    << booking.getCheckIn().toString() << ';' << booking.getCheckOut().toString() << ';' << booking.getTotalPrice() 
                    << ';' << booking.isActive() << '\n';
    }
}

Date parseDate(const std::string& text) {
    std::stringstream ss(text);      
    int d, m, y;
    char sep;
    ss >> d >> sep >> m >> sep >> y;
    if (!ss) {
        throw std::invalid_argument("Bad date");
    }
    return Date(d, m, y);
}

void HotelManager::loadFromFile() {
    std::ifstream file("rooms.txt");
    if (!file.is_open()) {
        return;
    }
    rooms.clear();
    std::string line;
    while (std::getline(file, line)) {
        try {
            std::stringstream ss(line);
            std::string type, numText, capText, priceText, extraText;
            std::getline(ss, type, ';');
            std::getline(ss, numText, ';');
            std::getline(ss, capText, ';');
            std::getline(ss, priceText, ';');
            std::getline(ss, extraText, ';');
            int num = std::stoi(numText);
            int cap = std::stoi(capText);
            int extra = std::stoi(extraText);
            double price = std::stod(priceText);
            RoomOptions opts;
            opts.breakfastDays = extra;
            opts.balcony = extra != 0;
            opts.jacuzzi = extra != 0;
            auto room = RoomFactory::createRoom(type, num, cap, price, opts);
            rooms.push_back(std::move(room));
        } catch (const std::exception& e) {
            std::cout << "Bad line: " << line << '\n';
        }
    }

    std::ifstream guestFile("guests.txt");
    if (!guestFile.is_open()) {
        return;
    }
    guests.clear();
    std::string guestLine;
    while (std::getline(guestFile, guestLine)) {
        try {
            std::stringstream ss(guestLine);
            std::string idText, name, contact;
            std::getline(ss, idText, ';');
            std::getline(ss, name, ';');
            std::getline(ss, contact, ';');
            int id = std::stoi(idText);
            guests.push_back(Guest(id, name, contact));
        } catch (const std::exception& e) {
            std::cout << "Bad line: " << guestLine << '\n';
        }
        
    }

    std::ifstream bookingFile("bookings.txt");
    if (!bookingFile.is_open()) {
        return;
    }
    bookings.clear();
    std::string bookingLine;
    while (std::getline(bookingFile, bookingLine)) {
        try {
            std::stringstream ss(bookingLine);
            std::string bookingIdText, roomNumberText, guestIdText, checkIn, checkOut, totalPriceText, activeText;
            std::getline(ss, bookingIdText, ';');
            std::getline(ss, roomNumberText, ';');
            std::getline(ss, guestIdText, ';');
            std::getline(ss, checkIn, ';');
            std::getline(ss, checkOut, ';');
            std::getline(ss, totalPriceText, ';');
            std::getline(ss, activeText, ';');
            int bookingId = std::stoi(bookingIdText);
            int roomNumber = std::stoi(roomNumberText);
            int guestId = std::stoi(guestIdText);
            double totalPrice = std::stod(totalPriceText);
            int active = std::stoi(activeText);
            bookings.push_back(Booking(bookingId, roomNumber, guestId, parseDate(checkIn), parseDate(checkOut), totalPrice, active));
        } catch (const std::exception& e) {
            std::cout << "Bad line: " << bookingLine << '\n';
        }
    }
}