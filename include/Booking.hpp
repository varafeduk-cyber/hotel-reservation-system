#pragma once
#include <stdexcept>
#include "Date.hpp"

class Booking{
    int bookingId_;
    int roomNumber_;
    int guestId_;
    Date checkIn_;
    Date checkOut_;
    double totalPrice_;
    bool active_;

    public:
        Booking(int bookingId, int roomNumber, int guestId,  const Date& checkIn, const Date& checkOut,  double totalPrice, bool active = true) : 
        bookingId_(bookingId), roomNumber_(roomNumber), guestId_(guestId), checkIn_(checkIn), 
        checkOut_(checkOut), totalPrice_(totalPrice), active_(active) {
            if (checkOut_ <= checkIn_) {
                throw std::invalid_argument("Check-out must be after check-in");
            }
        }

        bool overlaps(const Date& in, const Date& out) const { return checkIn_ < out && in < checkOut_; }
        bool overlaps(const Booking& other) const { return overlaps(other.checkIn_, other.checkOut_); }
        void cancel() {active_ = false; }
        bool isActive() const {return active_; }
        int getRoomNumber() const {return roomNumber_; }
        int getBookingId() const {return bookingId_; }
        int getGuestId() const {return guestId_; }
        const Date& getCheckIn() const {return checkIn_; }
        const Date& getCheckOut() const {return checkOut_; }
        double getTotalPrice() const {return totalPrice_; }
};