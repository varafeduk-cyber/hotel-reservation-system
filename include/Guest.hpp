#pragma once 
#include <string>
//#include <stdexcept>

class Guest {
    int  id_;
    std::string name_;
    std::string contact_;

    public:
        Guest(int id, const std::string& name, const std::string& contact): id_(id), name_(name), contact_(contact) {}
    
        int getId() const {return id_; }
        const std::string& getName() const {return name_; }
        const std::string& getContact() const {return contact_; }
        

};