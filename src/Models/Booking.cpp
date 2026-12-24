#include "Booking.h"
#include <iostream>
#include <ctime>
#include <string>
namespace { string money(double v){ long long n=(long long)(v+0.5); string a=to_string(n),b; for(int i=0;i<(int)a.size();i++){if(i>0&&(a.size()-i)%3==0)b+='.';b+=a[i];}return b;} }
using namespace std;
namespace { string formatTime(time_t value) { char buf[32]="Chua ghi nhan"; struct tm* t=localtime(&value); if(t) strftime(buf,sizeof(buf),"%Y-%m-%d %H:%M:%S",t); return buf; } }
Booking::Booking() : bookingID(0),roomNumber(0),nights(0),hotelID(""),username(""),arrivalDate(""),total(0),active(false),checkedIn(false),checkedOut(false),bookedAt(0),checkedInAt(0) {}
Booking::Booking(int id,string u,string h,int r,int n,double a,string date) : bookingID(id),roomNumber(r),nights(n),hotelID(h),username(u),arrivalDate(date),total(a),active(true),checkedIn(false),checkedOut(false),bookedAt(time(0)),checkedInAt(0) {}
int Booking::getID() const { return bookingID; }
int Booking::getRoomNumber() const { return roomNumber; }
int Booking::getNights() const { return nights; }
string Booking::getHotelID() const { return hotelID; }
string Booking::getUsername() const { return username; }
double Booking::getTotal() const { return total; }
bool Booking::isActive() const { return active; }
bool Booking::isCheckedIn() const { return checkedIn; }
bool Booking::isCheckedOut() const { return checkedOut; }
time_t Booking::getBookedAt() const { return bookedAt; }
time_t Booking::getCheckedInAt() const { return checkedInAt; }
string Booking::getBookedAtText() const { return bookedAt ? formatTime(bookedAt) : "Chua ghi nhan"; }
string Booking::getCheckedInAtText() const { return checkedInAt ? formatTime(checkedInAt) : "Chua check-in"; }
string Booking::getArrivalDate() const { return arrivalDate; }
void Booking::cancel() { active=false; }
bool Booking::checkIn() { if(!active || checkedIn) return false; checkedIn=true; checkedInAt=time(0); return true; }
bool Booking::checkOut() { if(!active || !checkedIn || checkedOut) return false; checkedOut=true; return true; }
void Booking::setCheckedOut(bool value) { checkedOut=value; }
void Booking::updateStay(int n,double amount) { nights=n; total=amount; }
void Booking::setBookedAt(time_t value) { bookedAt=value; }
void Booking::setCheckedInAt(time_t value) { checkedInAt=value; checkedIn=(value!=0); }
void Booking::setArrivalDate(string value) { arrivalDate=value; }
void Booking::display() const {
    cout << "Booking #" << bookingID << " | User: " << username << " | KS: " << hotelID << " | Phong: " << roomNumber
         << " | Ngay du kien nhan phong: " << (arrivalDate.empty()?"Chua nhap":arrivalDate) << " | So dem: " << nights << " | Tong: " << money(total) << " VND | Dat luc: " << getBookedAtText()
         << " | " << (active?(checkedOut?"Da checkout":checkedIn?"Da check-in":"Cho check-in"):"Da huy") << endl;
}
