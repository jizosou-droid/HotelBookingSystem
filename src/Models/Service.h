#ifndef SERVICE_H
#define SERVICE_H
#include <string>
using namespace std;

class Service {
private:
    int id;
    string name;
    string type; // MOTORBIKE: tinh theo ngay, SHUTTLE: tinh theo km
    double unitPrice;
    bool active;
public:
    Service();
    Service(int id, const string& name, const string& type, double unitPrice, bool active = true);
    int getID() const;
    string getName() const;
    string getType() const;
    double getUnitPrice() const;
    bool isActive() const;
    void setName(const string& value);
    void setUnitPrice(double value);
    void setActive(bool value);
    double calculateCost(int days, double kilometers) const;
    double calculateCost(double quantity) const;
    string getUnit() const;
    void display() const;
};
#endif
