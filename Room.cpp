#include "Room.h"
#include <iostream>
#include <string>
using namespace std;
namespace { string money(double v){ long long n=(long long)(v+0.5); string a=to_string(n),b; for(int i=0;i<(int)a.size();i++){if(i>0&&(a.size()-i)%3==0)b+='.';b+=a[i];}return b;} }
using namespace std;
Room::Room() : roomNumber(0),price(0),available(true) {}
Room::Room(int n,string h,string t,double p,bool a) : roomNumber(n),hotelID(h),roomType(t),price(p),available(a) {}
int Room::getNumber() const { return roomNumber; }
string Room::getHotelID() const { return hotelID; }
string Room::getType() const { return roomType; }
double Room::getPrice() const { return price; }
bool Room::isAvailable() const { return available; }
void Room::setAvailable(bool s) { available=s; }
void Room::setPrice(double p) { price=p; }
void Room::setType(string t) { roomType=t; }
void Room::display() const {
    cout << "Phong " << roomNumber << " | " << roomType << " | "
         << money(price) << " VND/dem | " << (available ? "Con trong" : "Da dat") << endl;
}
