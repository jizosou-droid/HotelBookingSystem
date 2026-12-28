#include "HotelSystem.h"
#include "Invoice.h"
#include "BookingService.h"
#include "RoomService.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>
using namespace std;

namespace {
bool confirmAction(const string &prompt) {
  char confirmation;
  cout << prompt << " (y/n): ";
  return (cin >> confirmation) && (confirmation == 'y' || confirmation == 'Y');
}

bool readInteger(const string &prompt, int &value) {
  cout << prompt;
  if (cin >> value)
    return true;
  if (cin.eof())
    return false;
  cin.clear();
  cin.ignore(10000, '\n');
  cout << "Du lieu khong hop le.\n";
  return false;
}
string formatMoney(double value) {
  long long n = (long long)(value + 0.5);
  string raw = to_string(n), result;
  for (int i = 0; i < (int)raw.size(); i++) {
    if (i > 0 && (raw.size() - i) % 3 == 0)
      result += '.';
    result += raw[i];
  }
  return result;
}
} // namespace

HotelSystem::HotelSystem()
    : admin("admin", "123", "Quan tri vien", "0900000000"), nextBookingID(1),
      nextRentalID(1), nextRideID(1) {
  loadHotels();
  loadRooms();
  loadCustomers();
  loadEmployees();
  loadAdmin();
  loadBookings();
  loadReviews();
  loadServices();
  loadRentals();
  loadRides();
  autoCancelExpiredBookings();
}
HotelSystem::~HotelSystem() {
  saveHotels();
  saveRooms();
  saveCustomers();
  saveEmployees();
  saveAdmin();
  saveBookings();
  saveReviews();
  saveServices();
  saveRentals();
  saveRides();
  for (int i = 0; i < hotels.size(); i++)
    delete hotels.get(i);
  for (int i = 0; i < rooms.size(); i++)
    delete rooms.get(i);
  for (int i = 0; i < customers.size(); i++)
    delete customers.get(i);
  for (int i = 0; i < employees.size(); i++)
    delete employees.get(i);
  for (int i = 0; i < bookings.size(); i++)
    delete bookings.get(i);
  for (int i = 0; i < reviews.size(); i++)
    delete reviews.get(i);
  for (int i = 0; i < services.size(); i++)
    delete services.get(i);
  for (int i = 0; i < rentals.size(); i++)
    delete rentals.get(i);
  for (int i = 0; i < rides.size(); i++)
    delete rides.get(i);
}
Hotel *HotelSystem::findHotel(string id) {
  for (int i = 0; i < hotels.size(); i++)
    if (hotels.get(i)->getID() == id)
      return hotels.get(i);
  return 0;
}
Room *HotelSystem::findRoom(string h, int n) {
  for (int i = 0; i < rooms.size(); i++)
    if (rooms.get(i)->getHotelID() == h && rooms.get(i)->getNumber() == n)
      return rooms.get(i);
  return 0;
}
Customer *HotelSystem::findCustomer(string u) {
  for (int i = 0; i < customers.size(); i++)
    if (customers.get(i)->getUsername() == u)
      return customers.get(i);
  return 0;
}
Booking *HotelSystem::findBooking(int id) {
  for (int i = 0; i < bookings.size(); i++)
    if (bookings.get(i)->getID() == id)
      return bookings.get(i);
  return 0;
}
Service *HotelSystem::findService(int id) {
  for (int i = 0; i < services.size(); i++)
    if (services.get(i)->getID() == id)
      return services.get(i);
  return 0;
}
void HotelSystem::loadHotels() {
  ifstream f("hotels.txt");
  string id, name, address;

  if (!f.is_open()) {
    cout << "\nLOI: KHONG MO DUOC hotels.txt!" << endl;
    return;
  }

  cout << "\nDA MO FILE hotels.txt THANH CONG!" << endl;

  while (getline(f, id, '|') && getline(f, name, '|') && getline(f, address)) {

    cout << "Du lieu doc duoc: " << id << " | " << name << " | " << address
         << endl;

    hotels.add(new Hotel(id, name, address));
  }

  cout << "\nTong so khach san doc duoc: " << hotels.size() << endl;

  f.close();
}
void HotelSystem::loadRooms() {
  ifstream f("rooms.txt");
  string line;
  if (!f.is_open())
    cout << "\nLOI: KHONG MO DUOC rooms.txt!\n";
  while (getline(f, line)) {
    int n = 0;
    double price = 0;
    char hid[100], type[100];
    int state = 1;
    if (sscanf(line.c_str(), "%d|%99[^|]|%99[^|]|%lf|%d", &n, hid, type, &price,
               &state) == 5)
      rooms.add(new Room(n, hid, type, price, state != 0));
  }
  if (rooms.size() == 0) {
    rooms.add(new Room(101, "KS01", "Standard", 450000));
    rooms.add(new Room(102, "KS01", "Deluxe", 700000));
    rooms.add(new Room(201, "KS01", "Suite", 1200000));
    rooms.add(new Room(101, "KS02", "Standard", 350000));
    rooms.add(new Room(202, "KS02", "Deluxe", 600000));
    saveRooms();
  }
}
void HotelSystem::loadEmployees() {
  ifstream f("employees.txt");
  string line;
  while (getline(f, line)) {
    char u[100], p[100], n[200], phone[100], zone[100] = "";
    int parsed =
        sscanf(line.c_str(), "%99[^|]|%99[^|]|%199[^|]|%99[^|]|%99[^|]", u, p,
               n, phone, zone);
    if (parsed >= 4)
      employees.add(new Employee(
          u, p, n, phone,
          parsed >= 5 ? zone : (hotels.size() ? hotels.get(0)->getID() : "")));
  }
}
void HotelSystem::loadAdmin() {
  ifstream f("admin.txt");
  string username, password, name, phone;
  if (getline(f, username, '|') && getline(f, password, '|') &&
      getline(f, name, '|') && getline(f, phone)) {
    admin.setPassword(password);
    admin.setFullName(name);
    admin.setPhone(phone);
  }
}
void HotelSystem::loadCustomers() {
  ifstream f("customers.txt");
  string u, p, n, s;
  if (!f.is_open())
    cout << "\nLOI: KHONG MO DUOC customers.txt!\n";
  while (getline(f, u, '|') && getline(f, p, '|') && getline(f, n, '|') &&
         getline(f, s))
    customers.add(new Customer(u, p, n, s));
  if (!findCustomer("customer"))
    customers.add(
        new Customer("customer", "123", "Khach hang mau", "0900000001"));
}
void HotelSystem::loadBookings() {
  ifstream f("bookings.txt");
  string line;
  while (getline(f, line)) {
    int id, room, nights, active, checked, checkedOut = 0;
    double total;
    long long booked = 0, checkin = 0;
    char user[100], hotel[100], arrival[100] = "";
    int parsed = sscanf(
        line.c_str(), "%d|%99[^|]|%99[^|]|%d|%d|%lf|%d|%d|%lld|%lld|%99[^|]|%d",
        &id, user, hotel, &room, &nights, &total, &active, &checked, &booked,
        &checkin, arrival, &checkedOut);
    if (parsed >= 8) {
      Booking *b = new Booking(id, user, hotel, room, nights, total);
      if (!active)
        b->cancel();
      if (parsed >= 9)
        b->setBookedAt((time_t)booked);
      else
        b->setBookedAt(
            time(0)); // Du lieu booking cu: gan moc tao booking hien tai
      if (parsed >= 10 && checked)
        b->setCheckedInAt((time_t)checkin);
      if (parsed >= 11)
        b->setArrivalDate(arrival);
      if (parsed >= 12)
        b->setCheckedOut(checkedOut != 0);
      bookings.add(b);
      if (id >= nextBookingID)
        nextBookingID = id + 1;
    }
  }
  syncRoomAvailability();
}
void HotelSystem::syncRoomAvailability() {
  RoomService::syncAvailability(rooms, bookings);
}
bool HotelSystem::hasEmployeeForHotel(string hotelID) {
  for (int i = 0; i < employees.size(); i++)
    if (employees.get(i)->getHotelID() == hotelID)
      return true;
  return false;
}
void HotelSystem::autoCancelExpiredBookings() {
  bool changed = false;
  time_t now = time(0);
  for (int i = 0; i < bookings.size(); i++) {
    Booking *b = bookings.get(i);
    if (BookingService::shouldCancel(*b, now)) {
      b->cancel();
      Room *r = findRoom(b->getHotelID(), b->getRoomNumber());
      if (r)
        r->setAvailable(true);
      cout << "Booking #" << b->getID()
           << " tu dong huy (qua 24 gio tu ngay nhan phong du kien, chua "
              "check-in).\n";
      changed = true;
    }
  }
  if (changed) {
    syncRoomAvailability();
    saveBookings();
    saveRooms();
  }
}
void HotelSystem::loadReviews() {
  ifstream f("reviews.txt");
  string line;
  if (!f.is_open())
    cout << "\nLOI: KHONG MO DUOC reviews.txt!\n";
  while (getline(f, line)) {
    int room, star;
    char user[100], hotel[100], comment[500];
    if (sscanf(line.c_str(), "%99[^|]|%99[^|]|%d|%d|%499[^\n]", user, hotel,
               &room, &star, comment) == 5)
      reviews.add(new Review(user, hotel, room, star, comment));
  }
}
void HotelSystem::loadServices() {
  ifstream f("services.txt");
  string line;
  while (getline(f, line)) {
    int id, active;
    double price;
    char name[200], type[40];
    if (sscanf(line.c_str(), "%d|%199[^|]|%39[^|]|%lf|%d", &id, name, type,
               &price, &active) == 5) {
      // Older airport-transfer and shuttle records remain readable but are no
      // longer offered.
      if (string(type).find("AMENITY_") == 0)
        continue;
      bool enabled = active != 0 && string(type) != "SHUTTLE" &&
                     string(type) != "AIRPORT_TRANSFER" &&
                     string(type) != "RIDE" &&
                     string(type) != "LOCAL_ACTIVITY" &&
                     string(type).find("AMENITY_") != 0;
      if (string(type) == "AMENITY") {
        price = 0;
        enabled = true;
      }
      Service *loaded = new Service(id, name, type, price, enabled);
      if (string(type) == "AMENITY")
        loaded->setName("Do dung them");
      services.add(loaded);
    }
  }
  const char *types[] = {"MOTORBIKE",    "CAR_RENTAL",    "CHAUFFEUR",
                         "ROOM_SERVICE", "HOUSEKEEPING",  "AMENITY",
                         "LAUNDRY",      "SPA",           "RESTAURANT",
                         "LUGGAGE",      "LATE_CHECKOUT", "CONCIERGE"};
  const char *names[] = {"Thuê xe máy",
                         "Thuê ô tô tự lái",
                         "Thuê xe có tài xế riêng",
                         "Đồ ăn/uống tại phòng",
                         "Dọn phòng",
                         "Đồ dùng thêm",
                         "Giặt ủi",
                         "Spa",
                         "Đặt bàn nhà hàng",
                         "Gửi hành lý",
                         "Trả phòng muộn",
                         "Hỗ trợ lễ tân"};
  double prices[] = {150000, 900000, 15000, 120000, 0,      0,
                     50000,  500000, 0,     0,      100000, 0};
  int nextID = 1;
  for (int i = 0; i < services.size(); i++)
    if (services.get(i)->getID() >= nextID)
      nextID = services.get(i)->getID() + 1;
  for (int t = 0; t < 12; t++) {
    bool found = false;
    for (int i = 0; i < services.size(); i++)
      if (services.get(i)->getType() == types[t])
        found = true;
    if (!found)
      services.add(new Service(nextID++, names[t], types[t], prices[t], true));
  }
  saveServices();
}
void HotelSystem::loadRentals() {
  ifstream f("rentals.txt");
  string line;
  while (getline(f, line)) {
    int id, bid, sid, days, status;
    double km, price, total, quantity;
    char user[100], unit[30], destination[100];
    int parsed = sscanf(
        line.c_str(), "%d|%d|%d|%99[^|]|%d|%lf|%lf|%lf|%d|%lf|%29[^|]|%99[^|]",
        &id, &bid, &sid, user, &days, &km, &price, &total, &status, &quantity,
        unit, destination);
    if (parsed >= 9) {
      if (parsed >= 11)
        rentals.add(new Rental(id, bid, sid, user, quantity, unit, price, total,
                               status, parsed >= 12 ? destination : ""));
      else
        rentals.add(
            new Rental(id, bid, sid, user, days, km, price, total, status));
      if (id >= nextRentalID)
        nextRentalID = id + 1;
    }
  }
}
void HotelSystem::loadRides() {
  ifstream f("rides.txt");
  string line;
  while (getline(f, line)) {
    int id, bid, sid, status, approved = 0, rejected = 0, cancelled = 0,
                              duration = 0;
    double km, price, total;
    char user[100], zone[100], direction[30], place[200], driver[100] = "",
                                                          request[500] = "";
    int parsed = sscanf(line.c_str(),
                        "%d|%d|%d|%d|%99[^|]|%99[^|]|%29[^|]|%199[^|]|%lf|%lf|%"
                        "lf|%99[^|]|%d|%d|%d|%d|%499[^|]",
                        &id, &bid, &sid, &status, user, zone, direction, place,
                        &km, &price, &total, driver, &approved, &rejected,
                        &cancelled, &duration, request);
    if (parsed >= 11) {
      RideOrder *order = new RideOrder(
          id, bid, sid, user, zone, direction, place, price,
          parsed >= 16 ? duration : 0, parsed >= 17 ? request : "");
      if (status >= 1 || parsed < 13 || approved)
        order->approve();
      if (parsed >= 14 && rejected)
        order->reject();
      if (parsed >= 15 && cancelled)
        order->cancel();
      if (status >= 2)
        order->complete(km, price);
      rides.add(order);
      if (id >= nextRideID)
        nextRideID = id + 1;
    }
  }
}
void HotelSystem::saveHotels() {
  ofstream f("hotels.txt");
  for (int i = 0; i < hotels.size(); i++)
    f << hotels.get(i)->getID() << "|" << hotels.get(i)->getName() << "|"
      << hotels.get(i)->getAddress() << "\n";
}
void HotelSystem::saveRooms() {
  ofstream f("rooms.txt");
  for (int i = 0; i < rooms.size(); i++) {
    Room *r = rooms.get(i);
    f << r->getNumber() << "|" << r->getHotelID() << "|" << r->getType() << "|"
      << fixed << setprecision(0) << r->getPrice() << "|"
      << (r->isAvailable() ? 1 : 0) << "\n";
  }
}
void HotelSystem::saveCustomers() {
  ofstream f("customers.txt");
  for (int i = 0; i < customers.size(); i++) {
    Customer *c = customers.get(i);
    f << c->getUsername() << "|" << c->getPassword() << "|" << c->getFullName()
      << "|" << c->getPhone() << "\n";
  }
}
void HotelSystem::saveEmployees() {
  ofstream f("employees.txt");
  for (int i = 0; i < employees.size(); i++) {
    Employee *e = employees.get(i);
    f << e->getUsername() << "|" << e->getPassword() << "|" << e->getFullName()
      << "|" << e->getPhone() << "|" << e->getHotelID() << "\n";
  }
}
void HotelSystem::saveAdmin() {
  ofstream f("admin.txt");
  f << "admin|" << admin.getPassword() << "|" << admin.getFullName() << "|"
    << admin.getPhone() << "\n";
}
void HotelSystem::saveBookings() {
  ofstream f("bookings.txt");
  for (int i = 0; i < bookings.size(); i++) {
    Booking *b = bookings.get(i);
    f << b->getID() << "|" << b->getUsername() << "|" << b->getHotelID() << "|"
      << b->getRoomNumber() << "|" << b->getNights() << "|" << fixed
      << setprecision(0) << b->getTotal() << "|" << (b->isActive() ? 1 : 0)
      << "|" << (b->isCheckedIn() ? 1 : 0) << "|" << (long long)b->getBookedAt()
      << "|" << (long long)b->getCheckedInAt() << "|" << b->getArrivalDate()
      << "|" << (b->isCheckedOut() ? 1 : 0) << "\n";
  }
}
void HotelSystem::saveReviews() {
  ofstream f("reviews.txt");
  for (int i = 0; i < reviews.size(); i++) {
    Review *r = reviews.get(i);
    f << r->getUsername() << "|" << r->getHotelID() << "|" << r->getRoomNumber()
      << "|" << r->getRating() << "|" << r->getComment() << "\n";
  }
}
void HotelSystem::saveServices() {
  ofstream f("services.txt");
  for (int i = 0; i < services.size(); i++) {
    Service *s = services.get(i);
    f << s->getID() << "|" << s->getName() << "|" << s->getType() << "|"
      << fixed << setprecision(0) << s->getUnitPrice() << "|"
      << (s->isActive() ? 1 : 0) << "\n";
  }
}
void HotelSystem::saveRentals() {
  ofstream f("rentals.txt");
  for (int i = 0; i < rentals.size(); i++) {
    Rental *r = rentals.get(i);
    f << r->getID() << "|" << r->getBookingID() << "|" << r->getServiceID()
      << "|" << r->getCustomerUsername() << "|" << r->getRentalDays() << "|"
      << fixed << setprecision(1) << r->getKilometers() << "|"
      << setprecision(0) << r->getUnitPriceAtRequest() << "|" << r->getTotal()
      << "|" << r->getStatus() << "|" << setprecision(1) << r->getQuantity()
      << "|" << r->getUnit() << "|" << r->getDestinationHotelID() << "\n";
  }
}
void HotelSystem::saveRides() {
  ofstream f("rides.txt");
  for (int i = 0; i < rides.size(); i++) {
    RideOrder *r = rides.get(i);
    string request = r->getRequest();
    for (char &c : request)
      if (c == '|')
        c = ';';
    f << r->getID() << "|" << r->getBookingID() << "|" << r->getServiceID()
      << "|" << r->getStatus() << "|" << r->getCustomerUsername() << "|"
      << r->getHotelZoneID() << "|" << r->getDirection() << "|" << r->getPlace()
      << "|" << fixed << setprecision(1) << r->getKilometers() << "|"
      << setprecision(0) << r->getUnitPrice() << "|" << r->getTotal()
      << "|Khong co tai khoan tai xe|" << (r->isApproved() ? 1 : 0) << "|"
      << (r->isRejected() ? 1 : 0) << "|" << (r->isCancelled() ? 1 : 0) << "|"
      << r->getDurationHours() << "|" << request << "\n";
  }
}
bool HotelSystem::issueInvoice(Booking *booking, Customer *customer) {
  Hotel *hotel = findHotel(booking->getHotelID());
  Room *room = findRoom(booking->getHotelID(), booking->getRoomNumber());
  double serviceTotal = 0;
  vector<string> lines;
  for (int i = 0; i < rentals.size(); i++) {
    Rental *r = rentals.get(i);
    if (r->getBookingID() != booking->getID() || r->getStatus() != 1)
      continue;
    Service *service = findService(r->getServiceID());
    string serviceName = service ? service->getName() : "Dich vu cu";
    string destination = "";
    if (!r->getDestinationHotelID().empty()) {
      Hotel *dest = findHotel(r->getDestinationHotelID());
      destination = dest ? dest->getName() : r->getDestinationHotelID();
    }
    ostringstream detail;
    detail << serviceName;
    if (!destination.empty())
      detail << " (den " << destination << ")";
    detail << ": " << r->getQuantity() << " " << r->getUnit() << " x "
           << formatMoney(r->getUnitPriceAtRequest())
           << " VND = " << formatMoney(r->getTotal()) << " VND";
    if (service && service->getType() == "AMENITY" &&
        !r->getDestinationHotelID().empty())
      detail << " | Mat hang: " << r->getDestinationHotelID();
    if (!r->getDestinationHotelID().empty() &&
        !findHotel(r->getDestinationHotelID()))
      detail << " | Ghi chu: " << r->getDestinationHotelID();
    lines.push_back(detail.str());
    serviceTotal += r->getTotal();
  }
  for (int i = 0; i < rides.size(); i++) {
    RideOrder *ride = rides.get(i);
    if (ride->getBookingID() != booking->getID() || ride->getStatus() != 2)
      continue;
    Hotel *zone = findHotel(ride->getHotelZoneID());
    string hotelName = zone ? zone->getName() : ride->getHotelZoneID();
    ostringstream detail;
    detail << "Dich vu thue xe co tai xe "
           << (ride->getDirection() == "FROM_HOTEL"
                   ? "tu " + hotelName + " den " + ride->getPlace()
                   : "tu " + ride->getPlace() + " den " + hotelName);
    detail << " | " << ride->getDurationHours() << " gio";
    if (!ride->getRequest().empty())
      detail << " | Yeu cau: " << ride->getRequest();
    detail << ".";
    lines.push_back(detail.str());
  }
  Invoice invoice(*booking, *customer, hotel, room, serviceTotal, lines);
  invoice.print(cout);
  char filename[64];
  sprintf(filename, "invoice_%d.txt", booking->getID());
  if (!invoice.saveToFile(filename)) {
    cout << "LOI ghi hoa don " << filename << "\n";
    return false;
  }
  cout << "Da xuat hoa don: " << filename << "\n";
  return true;
}
void HotelSystem::checkInBooking(Employee *employee) {
  NodeList<Booking *> options;
  cout << "Booking cho check-in:\n";
  for (int i = 0; i < bookings.size(); i++) {
    Booking *b = bookings.get(i);
    if (b->getHotelID() == employee->getHotelID() && b->isActive() &&
        !b->isCheckedIn()) {
      options.add(b);
      cout << options.size() << ". ";
      b->display();
    }
  }
  if (!options.size()) {
    cout << "Khong co booking cho check-in.\n";
    return;
  }
  int selection;
  if (!readInteger("Chon booking: ", selection) || selection < 1 ||
      selection > options.size())
    return;
  Booking *b = options.get(selection - 1);
  int id = b->getID();
  if (BookingService::arrivalDeadline(b->getArrivalDate()) > 0 &&
      time(0) >= BookingService::arrivalDeadline(b->getArrivalDate())) {
    autoCancelExpiredBookings();
    cout
        << "Booking da het han check-in (24 gio tu ngay nhan phong du kien).\n";
    return;
  }
  if (b->checkIn()) {
    saveBookings();
    cout << "Da xac nhan check-in cho booking #" << id << ".\n";
  }
}
void HotelSystem::exportBookingInvoice(Employee *employee) {
  NodeList<Booking *> options;
  cout << "Booking dang luu tru (chon de checkout):\n";
  for (int i = 0; i < bookings.size(); i++) {
    Booking *item = bookings.get(i);
    if (item->getHotelID() == employee->getHotelID() && item->isActive() &&
        item->isCheckedIn() && !item->isCheckedOut()) {
      options.add(item);
      Customer *guest = findCustomer(item->getUsername());
      cout << options.size() << ". "
           << (guest ? guest->getFullName() : item->getUsername()) << " | ";
      item->display();
    }
  }
  if (!options.size()) {
    cout << "Khong co booking dang luu tru de checkout.\n";
    return;
  }
  int selection;
  if (!readInteger("Chon booking can checkout: ", selection) || selection < 1 ||
      selection > options.size())
    return;
  Booking *b = options.get(selection - 1);
  int id = b->getID();
  Customer *c = findCustomer(b->getUsername());
  if (!b || !b->isActive() || !b->isCheckedIn() || b->isCheckedOut() || !c) {
    cout << "Booking phai da check-in, chua checkout va con hieu luc.\n";
    return;
  }
  for (int i = 0; i < rides.size(); i++)
    if (rides.get(i)->getBookingID() == id && !rides.get(i)->isRejected() &&
        !rides.get(i)->isCancelled() && rides.get(i)->getStatus() != 2) {
      cout << "Chuyen xe cua booking nay chua hoan tat; chua the checkout.\n";
      return;
    }
  if (issueInvoice(b, c) && b->checkOut()) {
    syncRoomAvailability();
    saveBookings();
    saveRooms();
    cout << "Da checkout booking #" << id
         << "; hoa don da luu va phong da duoc mo lai.\n";
  }
}
void HotelSystem::manageServices() {
  int choice;
  cout << "\n--- QUAN LY DICH VU ---\n";
  for (int i = 0; i < services.size(); i++)
    services.get(i)->display();
  cout << "1. Them dich vu xe may\n2. Them xe trung chuyen\n3. Bat/tat dich "
          "vu\n4. Doi don gia\n0. Quay lai\nChon: ";
  if (!(cin >> choice)) {
    cin.clear();
    cin.ignore(10000, '\n');
    return;
  }
  if (choice == 1 || choice == 2) {
    string name;
    double price;
    cout << "Ten dich vu: ";
    cin.ignore(10000, '\n');
    getline(cin, name);
    cout << "Don gia: ";
    if (!(cin >> price) || price <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Don gia khong hop le.\n";
      return;
    }
    int id = 1;
    for (int i = 0; i < services.size(); i++)
      if (services.get(i)->getID() >= id)
        id = services.get(i)->getID() + 1;
    services.add(new Service(id, name, choice == 1 ? "MOTORBIKE" : "SHUTTLE",
                             price, true));
    saveServices();
    cout << "Da them dich vu #" << id << ".\n";
  } else if (choice == 3 || choice == 4) {
    int id;
    cout << "Ma dich vu: ";
    if (!(cin >> id)) {
      cin.clear();
      cin.ignore(10000, '\n');
      return;
    }
    Service *s = findService(id);
    if (!s) {
      cout << "Khong tim thay dich vu.\n";
      return;
    }
    if (choice == 3)
      s->setActive(!s->isActive());
    else {
      double p;
      cout << "Don gia moi: ";
      if (!(cin >> p) || p <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Don gia khong hop le.\n";
        return;
      }
      s->setUnitPrice(p);
    }
    saveServices();
    cout << "Da cap nhat dich vu.\n";
  }
}
void HotelSystem::requestRental(Customer *customer) {
  int action;
  cout << "1. Dat dich vu\n2. Xem yeu cau dich vu\n3. Huy dich vu da dat\n0. "
          "Quay lai\nChon: ";
  if (!(cin >> action)) {
    cin.clear();
    cin.ignore(10000, '\n');
    return;
  }
  if (action == 2) {
    bool any = false;
    for (int i = 0; i < rentals.size(); i++)
      if (rentals.get(i)->getCustomerUsername() == customer->getUsername()) {
        Service *s = findService(rentals.get(i)->getServiceID());
        cout << (s ? s->getName() : "Dich vu cu") << " | ";
        rentals.get(i)->display();
        any = true;
      }
    for (int i = 0; i < rides.size(); i++)
      if (rides.get(i)->getCustomerUsername() == customer->getUsername()) {
        rides.get(i)->display();
        any = true;
      }
    if (!any)
      cout << "Chua co yeu cau dich vu.\n";
    return;
  }
  if (action == 3) {
    cancelServiceRequests(customer);
    return;
  }
  if (action != 1)
    return;
  NodeList<Booking *> options;
  cout << "Booking cua ban dang hoat dong:\n";
  for (int i = 0; i < bookings.size(); i++) {
    Booking *b = bookings.get(i);
    if (b->getUsername() == customer->getUsername() && b->isActive() &&
        !b->isCheckedOut()) {
      options.add(b);
      cout << options.size() << ". ";
      b->display();
    }
  }
  if (!options.size()) {
    cout << "Ban chua co booking phu hop.\n";
    return;
  }
  int choice;
  if (!readInteger("Chon booking: ", choice) || choice < 1 ||
      choice > options.size())
    return;
  placeRental(customer, options.get(choice - 1), false);
}
void HotelSystem::cancelServiceRequests(Customer *customer) {
  struct CancelOption {
    Rental *rental;
    RideOrder *ride;
  };
  vector<CancelOption> options;
  for (int i = 0; i < rentals.size(); i++) {
    Rental *r = rentals.get(i);
    Booking *b = findBooking(r->getBookingID());
    if (r->getCustomerUsername() == customer->getUsername() &&
        (r->getStatus() == 0 || r->getStatus() == 1) && b && b->isActive() &&
        !b->isCheckedOut()) {
      Service *s = findService(r->getServiceID());
      options.push_back(CancelOption{r, 0});
      cout << options.size() << ". " << (s ? s->getName() : "Dich vu") << " | ";
      r->display();
    }
  }
  for (int i = 0; i < rides.size(); i++) {
    RideOrder *r = rides.get(i);
    if (r->getCustomerUsername() == customer->getUsername() &&
        r->getStatus() == 0 && !r->isRejected() && !r->isCancelled()) {
      options.push_back(CancelOption{0, r});
      cout << options.size() << ". Thue xe co tai xe rieng | ";
      r->display();
    }
  }
  if (options.empty()) {
    cout << "Khong co yeu cau thue xe co tai xe nao con co the huy.\n";
    return;
  }
  cin.ignore(10000, '\n');
  string input;
  cout << "Chon mot hoac nhieu dich vu can huy (vi du 1 2): ";
  getline(cin, input);
  istringstream choices(input);
  vector<int> indexes;
  vector<bool> seen(options.size(), false);
  int pick;
  while (choices >> pick)
    if (pick >= 1 && pick <= (int)options.size() && !seen[pick - 1]) {
      indexes.push_back(pick - 1);
      seen[pick - 1] = true;
    }
  if (indexes.empty()) {
    cout << "Chua chon dich vu nao.\n";
    return;
  }
  int cancelled = 0;
  for (size_t i = 0; i < indexes.size(); i++) {
    CancelOption o = options[indexes[i]];
    if (o.rental)
      o.rental->cancel();
    else
      o.ride->cancel();
    cancelled++;
  }
  saveRentals();
  saveRides();
  cout << "Da huy " << cancelled << " yeu cau dich vu.\n";
}
void HotelSystem::placeRental(Customer *customer, Booking *booking,
                              bool confirmed) {
  NodeList<Service *> choices;
  cout << "Dich vu dang hoat dong:\n";
  for (int i = 0; i < services.size(); i++)
    if (services.get(i)->isActive()) {
      string type = services.get(i)->getType();
      bool staffCallOnly = type == "HOUSEKEEPING" || type == "LUGGAGE" ||
                           type == "CONCIERGE" || type == "AMENITY" ||
                           type.find("AMENITY_") == 0;
      if (!staffCallOnly) {
        choices.add(services.get(i));
        cout << choices.size() << ". ";
        services.get(i)->display();
      }
    }
  if (!choices.size()) {
    cout << "Hien khong co dich vu nao dang mo.\n";
    return;
  }
  int choice;
  if (!readInteger("Chon dich vu: ", choice) || choice < 1 ||
      choice > choices.size())
    return;
  Service *s = choices.get(choice - 1);
  if (s->getType() == "RIDE" || s->getType() == "CHAUFFEUR") {
    requestRide(customer, booking);
    return;
  }
  double quantity = 1;
  string dest = "";
  if (s->getType() == "MOTORBIKE" || s->getType() == "CAR_RENTAL") {
    if (!readInteger("So ngay: ", choice) || choice <= 0) {
      cout << "So ngay khong hop le.\n";
      return;
    }
    quantity = choice;
  } else if (s->getType() == "CHAUFFEUR") {
    cout << "So gio: ";
    if (!(cin >> quantity) || quantity <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "So gio khong hop le.\n";
      return;
    }
  } else if (s->getType() == "LAUNDRY") {
    cout << "So kg: ";
    if (!(cin >> quantity) || quantity <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "So kg khong hop le.\n";
      return;
    }
  } else if (s->getType() == "SPA" || s->getType() == "RESTAURANT" ||
             s->getType() == "ROOM_SERVICE" || s->getType() == "AMENITY" ||
             s->getType() == "LUGGAGE") {
    cout << "So luong: ";
    if (!(cin >> quantity) || quantity <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "So luong khong hop le.\n";
      return;
    }
  } else if (s->getType() == "LATE_CHECKOUT") {
    cout << "So gio tra muon: ";
    if (!(cin >> quantity) || quantity <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "So gio khong hop le.\n";
      return;
    }
  }
  if (s->getType() == "ROOM_SERVICE" || s->getType() == "HOUSEKEEPING" ||
      s->getType() == "AMENITY" || s->getType() == "RESTAURANT" ||
      s->getType() == "LUGGAGE" || s->getType() == "CONCIERGE") {
    cout << "Ghi chu chi tiet (mon/do dung, thoi gian, noi dung yeu cau): ";
    cin.ignore(10000, '\n');
    getline(cin, dest);
  }
  double total = s->calculateCost(quantity);
  rentals.add(new Rental(nextRentalID++, booking->getID(), s->getID(),
                         customer->getUsername(), quantity, s->getUnit(),
                         s->getUnitPrice(), total, confirmed ? 1 : 0, dest));
  saveRentals();
  cout << "Da ghi nhan " << s->getName() << ": " << quantity << " "
       << s->getUnit() << " | tam tinh " << formatMoney(total) << " VND"
       << (confirmed ? " (da xac nhan)" : " (cho nhan vien xac nhan)") << ".\n";
}
void HotelSystem::callStaff(Customer *customer) {
  NodeList<Booking *> bookingsHere;
  cout << "Booking cua ban dang check-in:\n";
  for (int i = 0; i < bookings.size(); i++) {
    Booking *b = bookings.get(i);
    if (b->getUsername() == customer->getUsername() && b->isActive() &&
        b->isCheckedIn() && !b->isCheckedOut()) {
      bookingsHere.add(b);
      cout << bookingsHere.size() << ". ";
      b->display();
    }
  }
  if (!bookingsHere.size()) {
    cout << "Chi booking dang check-in moi duoc goi nhan vien.\n";
    return;
  }
  int bookingChoice;
  if (!readInteger("Chon booking can goi nhan vien: ", bookingChoice) ||
      bookingChoice < 1 || bookingChoice > bookingsHere.size())
    return;
  const char *types[] = {"HOUSEKEEPING", "AMENITY", "LUGGAGE", "CONCIERGE"};
  NodeList<Service *> options;
  cout << "Chon mot hoac nhieu yeu cau (nhap so cach nhau boi dau cach, vi du "
          "2 3 5):\n";
  for (int t = 0; t < 4; t++)
    for (int i = 0; i < services.size(); i++)
      if (services.get(i)->isActive() &&
          services.get(i)->getType() == types[t]) {
        options.add(services.get(i));
        cout << options.size() << ". ";
        services.get(i)->display();
        break;
      }
  if (!options.size()) {
    cout << "Danh muc goi nhan vien dang trong.\n";
    return;
  }
  cin.ignore(10000, '\n');
  string input;
  getline(cin, input);
  istringstream selectedInput(input);
  vector<int> selected;
  int pick;
  vector<bool> seen(options.size(), false);
  while (selectedInput >> pick)
    if (pick >= 1 && pick <= options.size() && !seen[pick - 1]) {
      selected.push_back(pick - 1);
      seen[pick - 1] = true;
    }
  if (selected.empty()) {
    cout << "Chua chon yeu cau nao.\n";
    return;
  }
  Booking *booking = bookingsHere.get(bookingChoice - 1);
  int created = 0;
  for (size_t i = 0; i < selected.size(); i++) {
    Service *service = options.get(selected[i]);
    string type = service->getType(), note = "";
    int quantity = 1;
    if (type == "AMENITY") {
      const char *items[] = {"Khan uot", "Nuoc loc", "Bia", "Nuoc ngot",
                             "Snack"};
      double prices[] = {10000, 10000, 35000, 15000, 20000};
      cout << "Mat hang do dung them (co the chon nhieu):\n";
      for (int k = 0; k < 5; k++)
        cout << k + 1 << ". " << items[k] << " - " << formatMoney(prices[k])
             << " VND\n";
      string itemInput;
      cout << "Nhap so mat hang, cach nhau boi dau cach: ";
      getline(cin, itemInput);
      istringstream itemStream(itemInput);
      vector<int> itemPicks;
      vector<bool> itemSeen(5, false);
      int itemPick;
      while (itemStream >> itemPick)
        if (itemPick >= 1 && itemPick <= 5 && !itemSeen[itemPick - 1]) {
          itemSeen[itemPick - 1] = true;
          itemPicks.push_back(itemPick - 1);
        }
      if (itemPicks.empty()) {
        cout << "Chua chon mat hang nao.\n";
        continue;
      }
      for (size_t k = 0; k < itemPicks.size(); k++) {
        int index = itemPicks[k], qty = 0;
        while (true) {
          if (!readInteger(string("So luong ") + items[index] + ": ", qty))
            break;
          if (qty > 0)
            break;
          cout << "So luong phai lon hon 0.\n";
        }
        if (qty <= 0)
          continue;
        double total = qty * prices[index];
        rentals.add(new Rental(nextRentalID++, booking->getID(),
                               service->getID(), customer->getUsername(), qty,
                               "cai", prices[index], total, 0, items[index]));
        cout << "Da gui: " << items[index] << " x " << qty << " | tam tinh "
             << formatMoney(total) << " VND\n";
        created++;
      }
      continue;
    }
    bool countRequired = type == "LUGGAGE";
    if (countRequired) {
      while (true) {
        if (!readInteger("So luong " + service->getName() + ": ", quantity))
          return;
        if (quantity > 0)
          break;
        cout << "So luong phai lon hon 0.\n";
      }
      cin.ignore(10000, '\n');
    }
    if (type == "HOUSEKEEPING" || type == "CONCIERGE") {
      cout << (type == "HOUSEKEEPING" ? "Gio don phong/ghi chu: "
                                      : "Noi dung can le tan ho tro: ");
      getline(cin, note);
    }
    double total = service->calculateCost(quantity);
    rentals.add(new Rental(nextRentalID++, booking->getID(), service->getID(),
                           customer->getUsername(), quantity,
                           service->getUnit(), service->getUnitPrice(), total,
                           0, note));
    cout << "Da gui: " << service->getName() << " x " << quantity
         << " | tam tinh " << formatMoney(total) << " VND\n";
    created++;
  }
  if (created) {
    saveRentals();
    cout << "Da gui " << created << " yeu cau goi nhan vien cho booking #"
         << booking->getID() << ". Nhan vien se xac nhan/phuc vu.\n";
  }
}
void HotelSystem::requestRide(Customer *customer, Booking *booking) {
  NodeList<Hotel *> options;
  cout << "Chon khu vuc don xe theo khach san:\n";
  for (int i = 0; i < hotels.size(); i++)
    if (hasEmployeeForHotel(hotels.get(i)->getID())) {
      options.add(hotels.get(i));
      cout << options.size() << ". " << hotels.get(i)->getName() << " - "
           << hotels.get(i)->getAddress() << "\n";
    }
  int pick;
  if (!options.size() || !readInteger("Khu vuc: ", pick) || pick < 1 ||
      pick > options.size())
    return;
  Hotel *h = options.get(pick - 1);
  int direction;
  cout << "1. Di tu khach san den noi khac\n2. Di tu noi khac den khach san\n";
  if (!readInteger("Chon chieu di: ", direction) ||
      (direction != 1 && direction != 2))
    return;
  string place;
  cout << (direction == 1 ? "Diem den: " : "Diem don: ");
  cin.ignore(10000, '\n');
  getline(cin, place);
  if (place.empty()) {
    cout << "Diem di/den khong duoc de trong.\n";
    return;
  }
  int hours;
  if (!readInteger("So gio thue xe co tai xe: ", hours) || hours <= 0) {
    cout << "So gio khong hop le.\n";
    return;
  }
  cout << "Yeu cau chi tiet cho tai xe (noi dung, lich trinh...): ";
  string request;
  cin.ignore(10000, '\n');
  getline(cin, request);
  Service *rideService = 0;
  for (int i = 0; i < services.size(); i++)
    if (services.get(i)->getType() == "CHAUFFEUR")
      rideService = services.get(i);
  double rate = rideService ? rideService->getUnitPrice() : 15000;
  rides.add(new RideOrder(
      nextRideID++, booking->getID(), rideService ? rideService->getID() : 0,
      customer->getUsername(), h->getID(),
      direction == 1 ? "FROM_HOTEL" : "TO_HOTEL", place, rate, hours, request));
  saveRides();
  cout << "Da gui yeu cau thue xe co tai xe: " << hours << " gio | "
       << (direction == 1 ? "tu " + h->getName() + " den " + place
                          : "tu " + place + " den " + h->getName())
       << ". Nhan vien se dieu phoi va lien he phuong an phuc vu.\n";
}
void HotelSystem::employeeRequestRental(Employee *employee) {
  string name, phone;
  cout << "Ho ten khach (dung nhu luc dang ky): ";
  cin.ignore(10000, '\n');
  getline(cin, name);
  cout << "So dien thoai da dang ky: ";
  getline(cin, phone);
  Customer *customer = 0;
  for (int i = 0; i < customers.size(); i++)
    if (customers.get(i)->getFullName() == name &&
        customers.get(i)->getPhone() == phone) {
      if (customer) {
        cout << "Thong tin trung khop nhieu tai khoan; khong the xac dinh duy "
                "nhat.\n";
        return;
      }
      customer = customers.get(i);
    }
  if (!customer) {
    cout << "Khong tim thay khach voi dung ho ten va so dien thoai nay.\n";
    return;
  }
  cout << "Da xac minh tai khoan " << customer->getUsername()
       << ". Booking dang luu tru:\n";
  NodeList<Booking *> options;
  for (int i = 0; i < bookings.size(); i++) {
    Booking *b = bookings.get(i);
    if (b->getHotelID() == employee->getHotelID() &&
        b->getUsername() == customer->getUsername() && b->isActive() &&
        b->isCheckedIn() && !b->isCheckedOut()) {
      options.add(b);
      cout << options.size() << ". ";
      b->display();
    }
  }
  if (!options.size()) {
    cout << "Khach khong co booking dang luu tru de gan dich vu.\n";
    return;
  }
  int choice;
  if (!readInteger("Chon booking: ", choice) || choice < 1 ||
      choice > options.size())
    return;
  placeRental(customer, options.get(choice - 1), true);
}
void HotelSystem::manageRentalRequests(Employee *employee) {
  int action;
  cout << "1. Duyet yeu cau dich vu\n2. Dat dich vu ho khach\n0. Quay "
          "lai\nChon: ";
  if (!(cin >> action)) {
    cin.clear();
    cin.ignore(10000, '\n');
    return;
  }
  if (action == 2) {
    employeeRequestRental(employee);
    return;
  }
  if (action != 1)
    return;
  struct PendingService {
    Rental *rental;
    RideOrder *ride;
  };
  vector<PendingService> pending;
  cout << "Yeu cau dang cho:\n";
  for (int i = 0; i < rentals.size(); i++)
    if (rentals.get(i)->getStatus() == 0) {
      Rental *r = rentals.get(i);
      Booking *b = findBooking(r->getBookingID());
      if (!b || b->getHotelID() != employee->getHotelID())
        continue;
      pending.push_back(PendingService{r, 0});
      Service *s = findService(r->getServiceID());
      cout << pending.size() << ". " << (s ? s->getName() : "Dich vu cu")
           << " | ";
      r->display();
    }
  for (int i = 0; i < rides.size(); i++)
    if (!rides.get(i)->isApproved() && !rides.get(i)->isRejected() &&
        !rides.get(i)->isCancelled() && rides.get(i)->getStatus() == 0) {
      RideOrder *r = rides.get(i);
      Booking *b = findBooking(r->getBookingID());
      if (!b || b->getHotelID() != employee->getHotelID())
        continue;
      pending.push_back(PendingService{0, r});
      Customer *guest = findCustomer(r->getCustomerUsername());
      cout << pending.size() << ". Thue xe co tai xe rieng | Khach: "
           << (guest ? guest->getFullName() : r->getCustomerUsername())
           << " | ";
      r->display();
    }
  if (pending.empty()) {
    cout << "Khong co yeu cau dang cho.\n";
    return;
  }
  int decision;
  cout << "1. Xac nhan da chon\n2. Tu choi da chon\nChon thao tac: ";
  if (!(cin >> decision) || (decision != 1 && decision != 2)) {
    cin.clear();
    cin.ignore(10000, '\n');
    return;
  }
  cin.ignore(10000, '\n');
  string input;
  cout << "Nhap so thu tu can xu ly, cach nhau boi dau cach (vi du: 1 2): ";
  getline(cin, input);
  istringstream stream(input);
  int index, updated = 0;
  while (stream >> index) {
    if (index < 1 || index > (int)pending.size())
      continue;
    PendingService item = pending[index - 1];
    if (item.rental) {
      if (decision == 1)
        item.rental->confirm();
      else
        item.rental->reject();
    } else {
      if (decision == 1)
        item.ride->approve();
      else
        item.ride->reject();
    }
    updated++;
  }
  saveRentals();
  saveRides();
  cout << "Da cap nhat " << updated << " yeu cau.\n";
}
void HotelSystem::showRoomsByHotel(string id) {
  cout << "\n--- DANH SACH PHONG " << id << " (PHONG TRONG HIEN TRUOC) ---\n";
  for (int state = 1; state >= 0; state--)
    for (int i = 0; i < rooms.size(); i++) {
      Room *r = rooms.get(i);
      if (r->getHotelID() == id && (r->isAvailable() ? 1 : 0) == state)
        r->display();
    }
}
void HotelSystem::customerMenu(Customer *c) {
  int choice;
  do {
    autoCancelExpiredBookings();
    cout << "\n===== KHACH HANG: " << c->getFullName()
         << " =====\n1. Xem danh sach khach san\n2. Xem phong\n3. Dat "
            "phong\n4. Huy dat phong\n5. Lich su dat phong\n6. Danh gia "
            "phong\n7. Vao hang doi cho phong\n8. Dich vu khach san\n9. Goi "
            "nhan vien\n10. Cap nhat tai khoan\n0. Dang xuat\nChon: ";
    if (!(cin >> choice)) {
      if (cin.eof())
        break;
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Lua chon khong hop le.\n";
      continue;
    }
    if (choice == 1) {
      int shown = 0;
      for (int i = 0; i < hotels.size(); i++)
        if (hasEmployeeForHotel(hotels.get(i)->getID())) {
          cout << ++shown << ". ";
          hotels.get(i)->display();
        }
      if (!shown)
        cout << "Chua co khach san mo dat phong.\n";
    } else if (choice == 2) {
      NodeList<Hotel *> open;
      for (int i = 0; i < hotels.size(); i++)
        if (hasEmployeeForHotel(hotels.get(i)->getID())) {
          open.add(hotels.get(i));
          cout << open.size() << ". " << hotels.get(i)->getName() << " - "
               << hotels.get(i)->getAddress() << "\n";
        }
      if (!open.size()) {
        cout << "Chua co khach san mo dat phong.\n";
        continue;
      }
      int pick;
      if (!readInteger("Chon khach san: ", pick) || pick < 1 ||
          pick > open.size())
        continue;
      showRoomsByHotel(open.get(pick - 1)->getID());
    } else if (choice == 3) {
      NodeList<Hotel *> open;
      for (int i = 0; i < hotels.size(); i++)
        if (hasEmployeeForHotel(hotels.get(i)->getID())) {
          open.add(hotels.get(i));
          cout << open.size() << ". " << hotels.get(i)->getName() << " - "
               << hotels.get(i)->getAddress() << "\n";
        }
      if (!open.size()) {
        cout << "Chua co khach san mo dat phong.\n";
        continue;
      }
      int pick;
      if (!readInteger("Chon khach san: ", pick) || pick < 1 ||
          pick > open.size())
        continue;
      string h = open.get(pick - 1)->getID();
      NodeList<Room *> available;
      cout << "Phong con trong:\n";
      for (int i = 0; i < rooms.size(); i++)
        if (rooms.get(i)->getHotelID() == h && rooms.get(i)->isAvailable()) {
          available.add(rooms.get(i));
          cout << available.size() << ". Phong " << rooms.get(i)->getNumber()
               << " | " << rooms.get(i)->getType() << " | "
               << formatMoney(rooms.get(i)->getPrice()) << " VND/dem\n";
        }
      if (!available.size()) {
        cout << "Khach san nay khong con phong trong.\n";
        continue;
      }
      int roomChoice;
      if (!readInteger("Chon phong: ", roomChoice) || roomChoice < 1 ||
          roomChoice > available.size())
        continue;
      Room *r = available.get(roomChoice - 1);
      int room = r->getNumber(), nights;
      cout << "So dem: ";
      cin >> nights;
      if (nights <= 0) {
        cout << "So dem khong hop le.\n";
        continue;
      }
      string arrivalDate;
      cout << "Ngay du kien nhan phong (dd/mm/yyyy): ";
      cin >> arrivalDate;
      if (!BookingService::isFutureCalendarDate(arrivalDate)) {
        cout << "Ngay khong hop le; phai la ngay lich thuc trong tuong lai "
                "(dd/mm/yyyy).\n";
        continue;
      }
      Booking *b = new Booking(nextBookingID++, c->getUsername(), h, room,
                               nights, r->getPrice() * nights, arrivalDate);
      bookings.add(b);
      r->setAvailable(false);
      saveBookings();
      saveRooms();
      cout << "Dat phong thanh cong. Ma booking: " << b->getID()
           << " | Ngay du kien nhan: " << b->getArrivalDate()
           << " | Thoi gian tao booking: " << b->getBookedAtText()
           << " | Han check-in: 24 gio sau ngay nhan phong du kien.\n";
    } else if (choice == 4) {
      NodeList<Booking *> options;
      for (int i = 0; i < bookings.size(); i++) {
        Booking *b = bookings.get(i);
        if (b->getUsername() == c->getUsername() && b->isActive() &&
            !b->isCheckedIn()) {
          options.add(b);
          cout << options.size() << ". ";
          b->display();
        }
      }
      if (!options.size()) {
        cout << "Khong co booking co the huy.\n";
        continue;
      }
      int pick;
      if (!readInteger("Chon booking can huy: ", pick) || pick < 1 ||
          pick > options.size())
        continue;
      Booking *b = options.get(pick - 1);
      b->cancel();
      syncRoomAvailability();
      saveBookings();
      saveRooms();
      cout << "Da huy booking.\n";
    } else if (choice == 5) {
      for (int i = 0; i < bookings.size(); i++)
        if (bookings.get(i)->getUsername() == c->getUsername())
          bookings.get(i)->display();
    } else if (choice == 6) {
      NodeList<Booking *> options;
      for (int i = 0; i < bookings.size(); i++) {
        Booking *b = bookings.get(i);
        if (b->getUsername() == c->getUsername() && b->isCheckedIn()) {
          options.add(b);
          cout << options.size() << ". ";
          b->display();
        }
      }
      if (!options.size()) {
        cout << "Can co booking da check-in de danh gia.\n";
        continue;
      }
      int pick, star;
      if (!readInteger("Chon booking: ", pick) || pick < 1 ||
          pick > options.size())
        continue;
      Booking *b = options.get(pick - 1);
      cout << "So sao (1-5): ";
      if (!(cin >> star) || star < 1 || star > 5) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "So sao sai.\n";
        continue;
      }
      string comment;
      cout << "Nhan xet (khong dung ky tu |): ";
      cin.ignore(10000, '\n');
      getline(cin, comment);
      reviews.add(new Review(c->getUsername(), b->getHotelID(),
                             b->getRoomNumber(), star, comment));
      saveReviews();
      cout << "Cam on ban da danh gia.\n";
    } else if (choice == 7) {
      NodeList<Hotel *> open;
      for (int i = 0; i < hotels.size(); i++)
        if (hasEmployeeForHotel(hotels.get(i)->getID())) {
          open.add(hotels.get(i));
          cout << open.size() << ". " << hotels.get(i)->getName() << "\n";
        }
      if (!open.size()) {
        cout << "Chua co khach san mo dat phong.\n";
        continue;
      }
      int pick;
      if (!readInteger("Chon khach san muon vao hang doi: ", pick) ||
          pick < 1 || pick > open.size())
        continue;
      waitingQueue.push(c->getUsername() + " tai " +
                        open.get(pick - 1)->getName());
      cout << "Da them vao hang doi. Vi tri: " << waitingQueue.size() << "\n";
    } else if (choice == 8)
      requestRental(c);
    else if (choice == 9)
      callStaff(c);
    else if (choice == 10)
      updateAccount(c);
  } while (choice != 0);
}
void HotelSystem::adminMenu() {
  int choice;
  do {
    autoCancelExpiredBookings();
    cout << "\n===== QUAN TRI HE THONG =====\n1. Danh sach khach san\n2. Them "
            "khach san\n3. Them phong\n4. Sua gia phong\n5. Danh sach "
            "phong\n6. Danh sach khach hang\n7. Xem booking\n8. Thong ke doanh "
            "thu va booking\n9. Xem danh gia\n10. Dang ky tai khoan nhan "
            "vien\n11. Sua/xoa du lieu\n12. Quan ly dich vu\n13. Xoa tai khoan "
            "nhan vien\n14. Cap nhat tai khoan admin\n0. Dang xuat\nChon: ";
    if (!(cin >> choice)) {
      if (cin.eof())
        break;
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Lua chon khong hop le.\n";
      continue;
    }
    if (choice == 1) {
      for (int i = 0; i < hotels.size(); i++)
        hotels.get(i)->display();
    } else if (choice == 2) {
      string id, name, addr;
      cout << "Ma KS: ";
      cin >> id;
      if (findHotel(id)) {
        cout << "Ma da ton tai.\n";
        continue;
      }
      cout << "Ten KS: ";
      cin.ignore(10000, '\n');
      getline(cin, name);
      cout << "Dia chi: ";
      getline(cin, addr);
      hotels.add(new Hotel(id, name, addr));
      saveHotels();
      cout << "Da them khach san.\n";
    } else if (choice == 3) {
      string h, type;
      int n;
      double p;
      cout << "Ma KS: ";
      cin >> h;
      if (!findHotel(h)) {
        cout << "Khong co KS.\n";
        continue;
      }
      cout << "So phong: ";
      cin >> n;
      cout << "Loai phong: ";
      cin >> type;
      cout << "Gia/dem: ";
      cin >> p;
      if (findRoom(h, n) || p <= 0) {
        cout << "Phong da ton tai hoac gia sai.\n";
        continue;
      }
      rooms.add(new Room(n, h, type, p));
      saveRooms();
      cout << "Da them phong.\n";
    } else if (choice == 4) {
      string h;
      int n;
      double p;
      cout << "Ma KS va so phong: ";
      cin >> h >> n;
      Room *r = findRoom(h, n);
      if (!r) {
        cout << "Khong tim thay.\n";
        continue;
      }
      cout << "Gia moi: ";
      cin >> p;
      if (p <= 0) {
        cout << "Gia sai.\n";
        continue;
      }
      r->setPrice(p);
      saveRooms();
      cout << "Da cap nhat.\n";
    } else if (choice == 5) {
      for (int i = 0; i < hotels.size(); i++)
        showRoomsByHotel(hotels.get(i)->getID());
    } else if (choice == 6) {
      for (int i = 0; i < customers.size(); i++)
        cout << customers.get(i)->getUsername() << " | "
             << customers.get(i)->getFullName() << " | "
             << customers.get(i)->getPhone() << endl;
    } else if (choice == 7) {
      for (int i = 0; i < bookings.size(); i++)
        bookings.get(i)->display();
    } else if (choice == 8) {
      double revenue = 0;
      int active = 0, checked = 0, pending = 0;
      for (int i = 0; i < bookings.size(); i++) {
        Booking *b = bookings.get(i);
        if (b->isActive()) {
          active++;
          if (b->isCheckedIn())
            checked++;
          else
            pending++;
          revenue += b->getTotal();
        }
      }
      cout << "Booking con hieu luc: " << active << "\nDa check-in: " << checked
           << "\nCho check-in: " << pending
           << "\nTong gia tri booking: " << formatMoney(revenue) << " VND\n";
    } else if (choice == 9) {
      for (int i = 0; i < reviews.size(); i++)
        reviews.get(i)->display();
    } else if (choice == 10)
      registerEmployee();
    else if (choice == 11)
      editDeleteMenu();
    else if (choice == 12)
      manageServices();
    else if (choice == 13)
      deleteStaffAccount();
    else if (choice == 14)
      updateAccount(&admin);
  } while (choice != 0);
}
void HotelSystem::registerEmployee() {
  string u, p, n, phone;
  cout << "Ten dang nhap nhan vien: ";
  cin >> u;
  if (u == "admin" || findCustomer(u)) {
    cout << "Tai khoan da ton tai.\n";
    return;
  }
  for (int i = 0; i < employees.size(); i++)
    if (employees.get(i)->getUsername() == u) {
      cout << "Tai khoan da ton tai.\n";
      return;
    }
  cout << "Mat khau: ";
  cin >> p;
  cout << "Ho ten: ";
  cin.ignore(10000, '\n');
  getline(cin, n);
  cout << "So dien thoai: ";
  getline(cin, phone);
  NodeList<Hotel *> options;
  cout << "Chon khach san/khu vuc nhan vien phu trach:\n";
  for (int i = 0; i < hotels.size(); i++) {
    options.add(hotels.get(i));
    cout << options.size() << ". " << hotels.get(i)->getName() << " - "
         << hotels.get(i)->getAddress() << "\n";
  }
  int pick;
  if (!options.size() || !readInteger("Khach san/khu vuc: ", pick) ||
      pick < 1 || pick > options.size())
    return;
  employees.add(new Employee(u, p, n, phone, options.get(pick - 1)->getID()));
  saveEmployees();
  cout << "Da tao tai khoan nhan vien phu trach "
       << options.get(pick - 1)->getName() << ".\n";
}
void HotelSystem::updateAccount(User *user) {
  string name, phone, password;
  cin.ignore(10000, '\n');
  cout << "Ho ten moi (de trong de giu nguyen): ";
  getline(cin, name);
  if (!name.empty())
    user->setFullName(name);
  cout << "So dien thoai moi (de trong de giu nguyen): ";
  getline(cin, phone);
  if (!phone.empty())
    user->setPhone(phone);
  cout << "Mat khau moi (de trong de giu nguyen): ";
  getline(cin, password);
  if (!password.empty())
    user->setPassword(password);
  if (user->getRole() == "Customer")
    saveCustomers();
  else if (user->getRole() == "Employee")
    saveEmployees();
  else if (user->getRole() == "Admin")
    saveAdmin();
  cout << "Da cap nhat tai khoan.\n";
}
void HotelSystem::deleteStaffAccount() {
  if (!employees.size()) {
    cout << "Khong co tai khoan nhan vien.\n";
    return;
  }
  for (int i = 0; i < employees.size(); i++) {
    Employee *e = employees.get(i);
    Hotel *h = findHotel(e->getHotelID());
    cout << i + 1 << ". " << e->getFullName() << " (" << e->getUsername()
         << ") | " << (h ? h->getName() : "Chua gan") << "\n";
  }
  int pick;
  if (!readInteger("Chon nhan vien can xoa: ", pick) || pick < 1 ||
      pick > employees.size())
    return;
  Employee *e = employees.get(pick - 1);
  if (!confirmAction("Xac nhan xoa nhan vien " + e->getFullName()))
    return;
  delete e;
  employees.removeAt(pick - 1);
  saveEmployees();
  cout << "Da xoa tai khoan nhan vien.\n";
}
void HotelSystem::employeeMenu(Employee *e) {
  int choice;
  do {
    autoCancelExpiredBookings();
    Hotel *managed = findHotel(e->getHotelID());
    cout << "\n===== NHAN VIEN: " << e->getFullName() << " | PHU TRACH: "
         << (managed ? managed->getName() : "Chua gan khach san")
         << " =====\n1. Xem booking\n2. Xac nhan check-in\n3. Checkout va luu "
            "hoa don\n4. Phuc vu nguoi dau hang doi\n5. Quan ly dich vu\n6. "
            "Cap nhat tai khoan\n0. Dang xuat\nChon: ";
    if (!(cin >> choice)) {
      if (cin.eof())
        break;
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Lua chon khong hop le.\n";
      continue;
    }
    if (choice == 1) {
      for (int i = 0; i < bookings.size(); i++)
        if (bookings.get(i)->getHotelID() == e->getHotelID())
          bookings.get(i)->display();
    } else if (choice == 2)
      checkInBooking(e);
    else if (choice == 3)
      exportBookingInvoice(e);
    else if (choice == 4) {
      if (waitingQueue.empty())
        cout << "Khong co khach cho.\n";
      else {
        cout << "Phuc vu: " << waitingQueue.front() << endl;
        waitingQueue.pop();
      }
    } else if (choice == 5)
      manageRentalRequests(e);
    else if (choice == 6)
      updateAccount(e);
  } while (choice != 0);
}
void HotelSystem::editDeleteMenu() {
  int choice;
  do {
    cout << "\n===== SUA/XOA DU LIEU =====\n"
         << "1. Cap nhat khach san\n2. Xoa khach san\n"
         << "3. Cap nhat phong\n4. Xoa phong\n"
         << "5. Cap nhat khach hang\n6. Xoa khach hang\n"
         << "7. Cap nhat booking\n8. Xoa booking\n0. Quay lai\nChon: ";
    if (!(cin >> choice)) {
      if (cin.eof())
        break;
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Lua chon khong hop le.\n";
      continue;
    }

    if (choice == 1) {
      string id, name, address;
      cout << "Ma khach san can sua: ";
      cin >> id;
      Hotel *hotel = findHotel(id);
      if (!hotel) {
        cout << "Khong tim thay khach san.\n";
        continue;
      }
      cout << "Ten moi: ";
      cin.ignore(10000, '\n');
      getline(cin, name);
      cout << "Dia chi moi: ";
      getline(cin, address);
      hotel->setName(name);
      hotel->setAddress(address);
      saveHotels();
      cout << "Da cap nhat khach san.\n";
    } else if (choice == 2) {
      string id;
      cout << "Ma khach san can xoa: ";
      cin >> id;
      Hotel *hotel = findHotel(id);
      if (!hotel) {
        cout << "Khong tim thay khach san.\n";
        continue;
      }
      bool referenced = false;
      for (int i = 0; i < rooms.size(); i++)
        if (rooms.get(i)->getHotelID() == id)
          referenced = true;
      for (int i = 0; i < bookings.size(); i++)
        if (bookings.get(i)->getHotelID() == id)
          referenced = true;
      for (int i = 0; i < reviews.size(); i++)
        if (reviews.get(i)->getHotelID() == id)
          referenced = true;
      if (referenced) {
        cout << "Khong the xoa khach san con phong, booking hoac danh gia.\n";
        continue;
      }
      if (!confirmAction("Xac nhan xoa khach san"))
        continue;
      for (int i = 0; i < hotels.size(); i++) {
        if (hotels.get(i) == hotel) {
          delete hotel;
          hotels.removeAt(i);
          break;
        }
      }
      saveHotels();
      cout << "Da xoa khach san.\n";
    } else if (choice == 3) {
      string hotelID, type;
      int number;
      double price;
      cout << "Ma KS va so phong: ";
      cin >> hotelID >> number;
      Room *room = findRoom(hotelID, number);
      if (!room) {
        cout << "Khong tim thay phong.\n";
        continue;
      }
      cout << "Loai phong moi: ";
      cin >> type;
      cout << "Gia moi moi dem: ";
      cin >> price;
      if (price <= 0) {
        cout << "Gia khong hop le.\n";
        continue;
      }
      room->setType(type);
      room->setPrice(price);
      saveRooms();
      cout << "Da cap nhat phong.\n";
    } else if (choice == 4) {
      string hotelID;
      int number;
      cout << "Ma KS va so phong can xoa: ";
      cin >> hotelID >> number;
      Room *room = findRoom(hotelID, number);
      if (!room) {
        cout << "Khong tim thay phong.\n";
        continue;
      }
      bool referenced = false;
      for (int i = 0; i < bookings.size(); i++)
        if (bookings.get(i)->getHotelID() == hotelID &&
            bookings.get(i)->getRoomNumber() == number)
          referenced = true;
      for (int i = 0; i < reviews.size(); i++)
        if (reviews.get(i)->getHotelID() == hotelID &&
            reviews.get(i)->getRoomNumber() == number)
          referenced = true;
      if (referenced) {
        cout << "Khong the xoa phong da co booking hoac danh gia.\n";
        continue;
      }
      if (!confirmAction("Xac nhan xoa phong"))
        continue;
      for (int i = 0; i < rooms.size(); i++) {
        if (rooms.get(i) == room) {
          delete room;
          rooms.removeAt(i);
          break;
        }
      }
      saveRooms();
      cout << "Da xoa phong.\n";
    } else if (choice == 5) {
      string username, password, name, phone;
      cout << "Tai khoan can cap nhat: ";
      cin >> username;
      Customer *customer = findCustomer(username);
      if (!customer) {
        cout << "Khong tim thay khach hang.\n";
        continue;
      }
      cout << "Mat khau moi: ";
      cin >> password;
      cout << "Ho ten moi: ";
      cin.ignore(10000, '\n');
      getline(cin, name);
      cout << "So dien thoai moi: ";
      getline(cin, phone);
      customer->setPassword(password);
      customer->setFullName(name);
      customer->setPhone(phone);
      saveCustomers();
      cout << "Da cap nhat khach hang.\n";
    } else if (choice == 6) {
      string username;
      cout << "Tai khoan can xoa: ";
      cin >> username;
      Customer *customer = findCustomer(username);
      if (!customer) {
        cout << "Khong tim thay khach hang.\n";
        continue;
      }
      bool referenced = false;
      for (int i = 0; i < bookings.size(); i++)
        if (bookings.get(i)->getUsername() == username)
          referenced = true;
      for (int i = 0; i < reviews.size(); i++)
        if (reviews.get(i)->getUsername() == username)
          referenced = true;
      if (referenced) {
        cout << "Khong the xoa khach hang con booking hoac danh gia.\n";
        continue;
      }
      if (!confirmAction("Xac nhan xoa khach hang"))
        continue;
      for (int i = 0; i < customers.size(); i++) {
        if (customers.get(i) == customer) {
          delete customer;
          customers.removeAt(i);
          break;
        }
      }
      saveCustomers();
      cout << "Da xoa khach hang.\n";
    } else if (choice == 7) {
      int id, nights;
      cout << "Ma booking can cap nhat: ";
      cin >> id;
      Booking *booking = findBooking(id);
      if (!booking || !booking->isActive() || booking->isCheckedIn()) {
        cout << "Chi cap nhat booking dang hoat dong va chua thanh toan.\n";
        continue;
      }
      Room *room = findRoom(booking->getHotelID(), booking->getRoomNumber());
      if (!room) {
        cout << "Khong tim thay phong cua booking.\n";
        continue;
      }
      cout << "So dem moi: ";
      cin >> nights;
      if (nights <= 0) {
        cout << "So dem khong hop le.\n";
        continue;
      }
      booking->updateStay(nights, room->getPrice() * nights);
      saveBookings();
      cout << "Da cap nhat booking.\n";
    } else if (choice == 8) {
      int id;
      cout << "Ma booking can xoa: ";
      cin >> id;
      Booking *booking = findBooking(id);
      if (!booking) {
        cout << "Khong tim thay booking.\n";
        continue;
      }
      if (booking->isCheckedIn()) {
        cout << "Khong the xoa booking da thanh toan.\n";
        continue;
      }
      if (!confirmAction("Xac nhan xoa booking"))
        continue;
      if (booking->isActive()) {
        Room *room = findRoom(booking->getHotelID(), booking->getRoomNumber());
        if (room)
          room->setAvailable(true);
      }
      for (int i = 0; i < bookings.size(); i++) {
        if (bookings.get(i) == booking) {
          delete booking;
          bookings.removeAt(i);
          break;
        }
      }
      saveBookings();
      saveRooms();
      cout << "Da xoa booking.\n";
    }
  } while (choice != 0);
}
void HotelSystem::run() {
  int choice;
  do {
    cout << "\n========== HOTEL CHAIN MANAGEMENT ==========\n1. Dang nhap\n2. "
            "Dang ky khach hang\n0. Thoat\nChon: ";
    if (!(cin >> choice)) {
      if (cin.eof())
        break;
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Lua chon khong hop le.\n";
      continue;
    }
    if (choice == 1) {
      string u, p;
      cout << "Tai khoan: ";
      cin >> u;
      cout << "Mat khau: ";
      cin >> p;
      if (admin.login(u, p))
        adminMenu();
      else {
        Employee *e = 0;
        for (int i = 0; i < employees.size(); i++)
          if (employees.get(i)->login(u, p))
            e = employees.get(i);
        if (e)
          employeeMenu(e);
        else {
          Customer *c = findCustomer(u);
          if (c && c->login(u, p))
            customerMenu(c);
          else
            cout << "Sai tai khoan hoac mat khau.\n";
        }
      }
    } else if (choice == 2) {
      string u, p, n, s;
      cout << "Ten dang nhap: ";
      cin >> u;
      bool exists = (findCustomer(u) != 0) || u == "admin";
      for (int i = 0; i < employees.size(); i++)
        if (employees.get(i)->getUsername() == u)
          exists = true;
      if (exists) {
        cout << "Tai khoan da ton tai.\n";
        continue;
      }
      cout << "Mat khau: ";
      cin >> p;
      cout << "Ho ten: ";
      cin.ignore(10000, '\n');
      getline(cin, n);
      cout << "So dien thoai: ";
      getline(cin, s);
      customers.add(new Customer(u, p, n, s));
      saveCustomers();
      cout << "Dang ky thanh cong.\n";
    }
  } while (choice != 0);
}
