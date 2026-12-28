#ifndef RIDEORDER_H
#define RIDEORDER_H
#include <string>
using namespace std;
class RideOrder {
private:
    int id, bookingID, serviceID, status;
    string customerUsername, hotelZoneID, direction, place, request;
    double kilometers, unitPrice, total;
    int durationHours;
    bool approved, rejected, cancelled;
public:
    RideOrder();
    RideOrder(int id,int bookingID,int serviceID,const string& customer,const string& zone,
              const string& direction,const string& place,double unitPrice=15000,
              int durationHours=0,const string& request="");
    int getID() const;
    int getBookingID() const;
    int getServiceID() const;
    int getStatus() const;
    string getCustomerUsername() const;
    string getHotelZoneID() const;
    string getDirection() const;
    string getPlace() const;
    int getDurationHours() const;
    string getRequest() const;
    double getKilometers() const;
    double getUnitPrice() const;
    double getTotal() const;
    bool isApproved() const;
    bool isRejected() const;
    bool isCancelled() const;
    void approve();
    void reject();
    void cancel();
    bool complete(double kilometers,double unitPrice);
    void display() const;
};
#endif
