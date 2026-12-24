#ifndef ROOM_H
#define ROOM_H
#include <string>
using namespace std;

class Room {
private:
    int roomNumber;
    string hotelID, roomType;
    double price;
    bool available;
public:
    Room();
    Room(int number,string hid,string type,double cost,bool state=true);
    int getNumber() const;
    string getHotelID() const;
    string getType() const;
    double getPrice() const;
    bool isAvailable() const;
    void setAvailable(bool state);
    void setPrice(double cost);
    void setType(string type);
    void display() const;
};
#endif
