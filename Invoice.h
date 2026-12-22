#ifndef INVOICE_H
#define INVOICE_H
#include <iosfwd>
#include <string>
#include <vector>
class Booking; class Customer; class Hotel; class Room;
class Invoice {
private:
    std::string invoiceTime, bookingTime, arrivalDate, checkInTime, customerName, username, phone, hotelID, hotelName, hotelAddress, roomType;
    int bookingID, roomNumber, nights;
    double pricePerNight, total, serviceTotal;
    std::vector<std::string> serviceLines;
public:
    Invoice(const Booking& booking,const Customer& customer,const Hotel* hotel,const Room* room,double serviceAmount=0,const std::vector<std::string>& lines=std::vector<std::string>());
    void print(std::ostream& output) const;
    bool saveToFile(const std::string& filename) const;
};
#endif
