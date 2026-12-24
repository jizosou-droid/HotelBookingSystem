#include "User.h"
User::User() {}
User::User(string u,string p,string n,string s) : username(u),password(p),fullName(n),phone(s) {}
User::~User() {}
string User::getUsername() const { return username; }
string User::getPassword() const { return password; }
string User::getFullName() const { return fullName; }
string User::getPhone() const { return phone; }
void User::setPassword(const string& value) { password=value; }
void User::setFullName(const string& value) { fullName=value; }
void User::setPhone(const string& value) { phone=value; }
bool User::login(string u,string p) const { return username==u && password==p; }
Customer::Customer() {}
Customer::Customer(string u,string p,string n,string s) : User(u,p,n,s) {}
string Customer::getRole() const { return "Customer"; }
Employee::Employee() {}
Employee::Employee(string u,string p,string n,string s,string h) : User(u,p,n,s),hotelID(h) {}
string Employee::getHotelID() const { return hotelID; }
void Employee::setHotelID(const string& value) { hotelID=value; }
string Employee::getRole() const { return "Employee"; }
Driver::Driver() {}
Driver::Driver(string u,string p,string n,string s,string zone) : User(u,p,n,s),hotelZoneID(zone) {}
string Driver::getHotelZoneID() const { return hotelZoneID; }
string Driver::getRole() const { return "Driver"; }
Admin::Admin() {}
Admin::Admin(string u,string p,string n,string s) : User(u,p,n,s) {}
string Admin::getRole() const { return "Admin"; }
