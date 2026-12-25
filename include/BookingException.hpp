#pragma once
#include <stdexcept>
#include <string>

class BookingException : public std::runtime_error {
    public: 
        explicit BookingException(const std::string& msg) : std::runtime_error(msg) {}
};