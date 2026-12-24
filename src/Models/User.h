#ifndef USER_H
#define USER_H
#include <string>
using namespace std;

class User {
protected:
    string username, password, fullName, phone;
public:
    User();
    User(string u, string p, string n, string s);
    virtual ~User();
    string getUsername() const;
    string getPassword() const;
    string getFullName() const;
    string getPhone() const;
    void setPassword(const string& value);
    void setFullName(const string& value);
    void setPhone(const string& value);
    virtual string getRole() const = 0;
    bool login(string u, string p) const;
};

class Customer : public User {
public:
    Customer();
    Customer(string u, string p, string n, string s);
    string getRole() const;
};

class Employee : public User {
private:
    string hotelID;
public:
    Employee();
    Employee(string u,string p,string n,string s,string hotelID="");
    string getHotelID() const;
    void setHotelID(const string& value);
    string getRole() const;
};

class Driver : public User {
private:
    string hotelZoneID;
public:
    Driver();
    Driver(string u,string p,string n,string s,string zone);
    string getHotelZoneID() const;
    string getRole() const;
};

class Admin : public User {
public:
    Admin();
    Admin(string u, string p, string n, string s);
    string getRole() const;
};
#endif
