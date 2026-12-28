#include "RideOrder.h"
#include <iostream>
#include <iomanip>
namespace { string money(double value){long long n=(long long)(value+0.5);string raw=to_string(n),out;for(size_t i=0;i<raw.size();i++){if(i>0&&(raw.size()-i)%3==0)out+='.';out+=raw[i];}return out;} }
RideOrder::RideOrder():id(0),bookingID(0),serviceID(0),status(0),kilometers(0),unitPrice(0),total(0),durationHours(0),approved(false),rejected(false),cancelled(false){}
RideOrder::RideOrder(int i,int b,int s,const string& u,const string& zone,const string& dir,const string& p,double price,int hours,const string& req)
 :id(i),bookingID(b),serviceID(s),status(0),customerUsername(u),hotelZoneID(zone),direction(dir),place(p),request(req),kilometers(0),unitPrice(price),total(0),durationHours(hours),approved(false),rejected(false),cancelled(false){}
int RideOrder::getID()const{return id;} int RideOrder::getBookingID()const{return bookingID;} int RideOrder::getServiceID()const{return serviceID;}
int RideOrder::getStatus()const{return status;} string RideOrder::getCustomerUsername()const{return customerUsername;} string RideOrder::getHotelZoneID()const{return hotelZoneID;}
string RideOrder::getDirection()const{return direction;} string RideOrder::getPlace()const{return place;}
int RideOrder::getDurationHours()const{return durationHours;}
string RideOrder::getRequest()const{return request;}
double RideOrder::getKilometers()const{return kilometers;} double RideOrder::getUnitPrice()const{return unitPrice;} double RideOrder::getTotal()const{return total;}
bool RideOrder::isApproved()const{return approved;} bool RideOrder::isRejected()const{return rejected;} bool RideOrder::isCancelled()const{return cancelled;}
void RideOrder::approve(){if(!rejected&&!cancelled&&status==0)approved=true;}
void RideOrder::reject(){if(status==0&&!cancelled)rejected=true;}
void RideOrder::cancel(){if(status==0&&!rejected)cancelled=true;}
bool RideOrder::complete(double km,double price){if(!approved||(status!=0&&status!=1)||km<=0)return false;kilometers=km;unitPrice=price;total=km*price;status=2;return true;}
void RideOrder::display()const{cout<<"Khach: "<<customerUsername<<" | "<<(direction=="FROM_HOTEL"?"Tu khach san den ":"Tu ")<<place<<(direction=="TO_HOTEL"?" den khach san":"")<<" | Trang thai: "<<(cancelled?"Da huy":rejected?"Bi tu choi":!approved?"Cho nhan vien duyet":status==0?"Cho nhan vien dieu phoi":status==2?"Hoan tat":"Dang xu ly");if(status==2)cout<<" | "<<fixed<<setprecision(1)<<kilometers<<" km | "<<money(total)<<" VND";cout<<endl;}
