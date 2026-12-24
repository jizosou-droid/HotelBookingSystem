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
    string kind=type=="MOTORBIKE"?"Thuê xe máy":type=="CAR_RENTAL"?"Thuê ô tô tự lái":type=="CHAUFFEUR"?"Thuê xe có tài xế riêng":type=="RIDE"?"Đặt xe có tài xế":type=="ROOM_SERVICE"?"Đồ ăn/uống tại phòng":type=="HOUSEKEEPING"?"Dọn phòng":type=="AMENITY"?"Đồ dùng thêm":type=="AMENITY_WIPES"?"Khăn ướt":type=="AMENITY_BEER"?"Bia":type=="AMENITY_WATER"?"Nước lọc":type=="AMENITY_SODA"?"Nước ngọt":type=="AMENITY_SNACK"?"Snack":type=="LAUNDRY"?"Giặt ủi":type=="SPA"?"Spa":type=="RESTAURANT"?"Đặt bàn nhà hàng":type=="LUGGAGE"?"Gửi hành lý":type=="LATE_CHECKOUT"?"Trả phòng muộn":type=="CONCIERGE"?"Hỗ trợ lễ tân":type=="SHUTTLE"?"Xe trung chuyển":"Dịch vụ";
    cout << "Ma dich vu: " << id << " | Ten: " << name << " | Loai: "
         << kind
         << " | Don gia: " << fixed << setprecision(0) << unitPrice << " VND/"
         << getUnit()
         << " | " << (active ? "Dang hoat dong" : "Ngung hoat dong") << endl;
}
