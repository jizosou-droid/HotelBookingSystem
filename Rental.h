#ifndef RENTAL_H
#define RENTAL_H
#include <string>
using namespace std;

class Rental {
private:
    int id;
    int bookingID;
    int serviceID;
    string customerUsername;
    int rentalDays;
    double kilometers;
    double unitPriceAtRequest;
    double total;
    int status; // 0: cho xac nhan, 1: da xac nhan, 2: tu choi
    double quantity;
    string unit, destinationHotelID;
public:
    Rental();
    Rental(int id, int bookingID, int serviceID, const string& username,
           int days, double km, double unitPrice, double total, int status = 0);
    Rental(int id, int bookingID, int serviceID, const string& username,
           double quantity, const string& unit, double unitPrice, double total,
           int status, const string& destinationHotelID);
    int getID() const;
    int getBookingID() const;
    int getServiceID() const;
    string getCustomerUsername() const;
    int getRentalDays() const;
    double getKilometers() const;
    double getUnitPriceAtRequest() const;
    double getTotal() const;
    int getStatus() const;
    double getQuantity() const;
    string getUnit() const;
    string getDestinationHotelID() const;
    void confirm();
    void reject();
    void cancel();
    void display() const;
};
#endif
