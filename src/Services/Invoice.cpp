#include "Invoice.h"
#include "Booking.h"
#include "Hotel.h"
#include "Room.h"
#include "User.h"
#include <ctime>
#include <fstream>
#include <ostream>
#include <string>
namespace { std::string money(double v){ long long n=(long long)(v+0.5); std::string a=std::to_string(n),b; for(int i=0;i<(int)a.size();i++){if(i>0&&(a.size()-i)%3==0)b+='.';b+=a[i];}return b;} }
namespace { std::string formatTime(time_t value) { char buf[32]="Chua ghi nhan"; struct tm* t=localtime(&value); if(t) strftime(buf,sizeof(buf),"%Y-%m-%d %H:%M:%S",t); return buf; } }
Invoice::Invoice(const Booking& b,const Customer& c,const Hotel* h,const Room* r,double serviceAmount,const std::vector<std::string>& lines)
 : invoiceTime(formatTime(time(0))),bookingTime(b.getBookedAtText()),arrivalDate(b.getArrivalDate()),checkInTime(b.getCheckedInAtText()),customerName(c.getFullName()),username(c.getUsername()),phone(c.getPhone()),hotelID(b.getHotelID()),hotelName(h?h->getName():""),hotelAddress(h?h->getAddress():""),roomType(r?r->getType():""),bookingID(b.getID()),roomNumber(b.getRoomNumber()),nights(b.getNights()),pricePerNight(r?r->getPrice():0),total(b.getTotal()),serviceTotal(serviceAmount),serviceLines(lines) {}
void Invoice::print(std::ostream& out) const {
 out << "============= HOA DON KHACH SAN =============\n" << "Thoi gian xuat: "<<invoiceTime<<"\nMa booking: "<<bookingID<<"\nKhach hang: "<<customerName<<" ("<<username<<")\nDien thoai: "<<phone<<"\nMa khach san: "<<hotelID<<"\nTen khach san: "<<hotelName<<"\nDia chi: "<<hotelAddress<<"\nPhong: "<<roomNumber<<" - "<<roomType<<"\nGia/dem: "<<money(pricePerNight)<<" VND\nSo dem: "<<nights<<"\nTien phong: "<<money(total)<<" VND\n--- CHI TIET DICH VU ---\n";
 if(serviceLines.empty()) out << "Khong su dung dich vu\n";
 else for(size_t i=0;i<serviceLines.size();i++) out << serviceLines[i] << "\n";
 out << "Tong tien dich vu: "<<money(serviceTotal)<<" VND\nTong thanh toan: "<<money(total+serviceTotal)<<" VND\nThoi gian dat: "<<bookingTime<<"\nThoi gian check-in: "<<checkInTime<<"\nThoi gian check-out (xuat hoa don): "<<invoiceTime<<"\n=============================================\n";
}
bool Invoice::saveToFile(const std::string& filename) const { std::ofstream f(filename.c_str()); if(!f.is_open()) return false; print(f); return (bool)f; }
