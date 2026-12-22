#ifndef HOTEL_H
#define HOTEL_H
#include <string>
using namespace std;

class Hotel {
private:
    string hotelID, hotelName, address;
public:
    Hotel();
    Hotel(string id, string name, string addr);
    string getID() const;
    string getName() const;
    string getAddress() const;
    void setName(const string& name);
    void setAddress(const string& address);
    void display() const;
};
#endif
