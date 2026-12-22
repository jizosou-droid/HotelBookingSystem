#include "Service.h"
#include <iostream>
#include <iomanip>

Service::Service() : id(0), unitPrice(0), active(false) {}
Service::Service(int i, const string& n, const string& t, double p, bool a)
    : id(i), name(n), type(t), unitPrice(p), active(a) {}
int Service::getID() const { return id; }
string Service::getName() const { return name; }
string Service::getType() const { return type; }
double Service::getUnitPrice() const { return unitPrice; }
bool Service::isActive() const { return active; }
void Service::setName(const string& value) { name = value; }
void Service::setUnitPrice(double value) { if (value >= 0) unitPrice = value; }
void Service::setActive(bool value) { active = value; }
double Service::calculateCost(int days, double kilometers) const {
    return calculateCost(type == "SHUTTLE" ? kilometers : days);
}
double Service::calculateCost(double quantity) const { return unitPrice * (quantity > 0 ? quantity : 0); }
string Service::getUnit() const {
    if(type=="MOTORBIKE" || type=="CAR_RENTAL") return "ngay";
    if(type=="RIDE" || type=="CHAUFFEUR") return "km";
    if(type=="SHUTTLE") return "km";
    if(type=="LAUNDRY") return "kg";
    if(type=="SPA") return "luot";
    if(type=="ROOM_SERVICE") return "don";
    if(type=="RESTAURANT") return "nguoi";
    if(type=="AMENITY") return "mon";
    if(type=="LUGGAGE") return "vali";
    if(type=="LATE_CHECKOUT") return "gio";
    if(type=="HOUSEKEEPING" || type=="CONCIERGE") return "yeu cau";
    if(type=="AMENITY_WIPES" || type=="AMENITY_SNACK") return "goi";
    if(type=="AMENITY_BEER" || type=="AMENITY_SODA") return "lon";
    if(type=="AMENITY_WATER") return "chai";
    return "don vi";
}
void Service::display() const {
    string kind=type=="MOTORBIKE"?"Thue xe may":type=="CAR_RENTAL"?"Thue o to tu lai":type=="CHAUFFEUR"?"Thue xe co tai xe rieng":type=="RIDE"?"Dat xe co tai xe":type=="ROOM_SERVICE"?"Do an/uong tai phong":type=="HOUSEKEEPING"?"Don phong":type=="AMENITY"?"Do dung them":type=="AMENITY_WIPES"?"Khan uot":type=="AMENITY_BEER"?"Bia":type=="AMENITY_WATER"?"Nuoc loc":type=="AMENITY_SODA"?"Nuoc ngot":type=="AMENITY_SNACK"?"Snack":type=="LAUNDRY"?"Giat ui":type=="SPA"?"Spa":type=="RESTAURANT"?"Dat ban nha hang":type=="LUGGAGE"?"Gui hanh ly":type=="LATE_CHECKOUT"?"Tra phong muon":type=="CONCIERGE"?"Ho tro le tan":type=="SHUTTLE"?"Xe trung chuyen cu":"Dich vu";
    cout << "Ma dich vu: " << id << " | Ten: " << name << " | Loai: "
         << kind
         << " | Don gia: " << fixed << setprecision(0) << unitPrice << " VND/"
         << getUnit()
         << " | " << (active ? "Dang hoat dong" : "Ngung hoat dong") << endl;
}
