#ifndef BOOKING_H
#define BOOKING_H
#include <string>
#include <ctime>
using namespace std;
class Booking {
private:
    int bookingID, roomNumber, nights;
    string hotelID, username, arrivalDate;
    double total;
    bool active, checkedIn, checkedOut;
    time_t bookedAt, checkedInAt;
public:
    Booking();
    Booking(int id,string user,string hotel,int room,int n,double amount,string arrivalDate="");
    int getID() const;
    int getRoomNumber() const;
    int getNights() const;
    string getHotelID() const;
    string getUsername() const;
    double getTotal() const;
    bool isActive() const;
    bool isCheckedIn() const;
    bool isCheckedOut() const;
    time_t getBookedAt() const;
    time_t getCheckedInAt() const;
    string getBookedAtText() const;
    string getCheckedInAtText() const;
    string getArrivalDate() const;
    void cancel();
    bool checkIn();
    bool checkOut();
    void setCheckedOut(bool value);
    void updateStay(int nights, double amount);
    void setBookedAt(time_t value);
    void setCheckedInAt(time_t value);
    void setArrivalDate(string value);
    void display() const;
};
#endif
