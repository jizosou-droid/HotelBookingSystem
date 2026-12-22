#ifndef HOTELSYSTEM_H
#define HOTELSYSTEM_H
#include "NodeList.h"
#include "Stack.h"
#include "Queue.h"
#include "Hotel.h"
#include "Room.h"
#include "User.h"
#include "Booking.h"
#include "Review.h"
#include "Service.h"
#include "Rental.h"
#include "RideOrder.h"
#include <string>
using namespace std;

class HotelSystem {
private:
    NodeList<Hotel*> hotels;
    NodeList<Room*> rooms;
    NodeList<Customer*> customers;
    NodeList<Employee*> employees;
    NodeList<Driver*> drivers;
    NodeList<Booking*> bookings;
    NodeList<Review*> reviews;
    NodeList<Service*> services;
    NodeList<Rental*> rentals;
    NodeList<RideOrder*> rides;
    Admin admin;
    Queue<string> waitingQueue;
    int nextBookingID;
    int nextRentalID;
    int nextRideID;

    Hotel* findHotel(string id);
    Room* findRoom(string hotel,int number);
    Customer* findCustomer(string username);
    Booking* findBooking(int id);
    Service* findService(int id);
    Driver* findDriver(string username);
    void loadHotels();
    void loadRooms();
    void loadCustomers();
    void loadEmployees();
    void loadAdmin();
    void loadDrivers();
    void loadBookings();
    void loadReviews();
    void loadServices();
    void loadRentals();
    void loadRides();
    void autoCancelExpiredBookings();
    void syncRoomAvailability();
    bool hasEmployeeForHotel(string hotelID);
    void saveHotels();
    void saveRooms();
    void saveCustomers();
    void saveEmployees();
    void saveAdmin();
    void saveDrivers();
    void saveBookings();
    void saveReviews();
    void saveServices();
    void saveRentals();
    void saveRides();
    void customerMenu(Customer* customer);
    void adminMenu();
    void employeeMenu(Employee* employee);
    void registerEmployee();
    void registerDriver();
    void deleteStaffAccount();
    void updateAccount(User* user);
    void editDeleteMenu();
    void showRoomsByHotel(string hotelID);
    bool issueInvoice(Booking* booking, Customer* customer);
    void checkInBooking(Employee* employee);
    void exportBookingInvoice(Employee* employee);
    void manageServices();
    void manageRentalRequests(Employee* employee);
    void requestRental(Customer* customer);
    void callStaff(Customer* customer);
    void cancelServiceRequests(Customer* customer);
    void employeeRequestRental(Employee* employee);
    void placeRental(Customer* customer, Booking* booking, bool confirmed);
    void driverMenu(Driver* driver);
    void requestRide(Customer* customer, Booking* booking);
public:
    HotelSystem();
    ~HotelSystem();
    void run();
};
#endif
