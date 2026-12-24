#include "Hotel.h"
#include <iostream>
using namespace std;
Hotel::Hotel() {}
Hotel::Hotel(string id,string name,string addr) : hotelID(id),hotelName(name),address(addr) {}
string Hotel::getID() const { return hotelID; }
string Hotel::getName() const { return hotelName; }
string Hotel::getAddress() const { return address; }
void Hotel::setName(const string& name) { hotelName=name; }
void Hotel::setAddress(const string& addr) { address=addr; }
void Hotel::display() const {
    cout << "Ma KS: " << hotelID << " | Ten: " << hotelName << " | Dia chi: " << address << endl;
}
