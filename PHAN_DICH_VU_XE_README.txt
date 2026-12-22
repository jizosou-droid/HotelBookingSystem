PHAN BO SUNG MO HINH DICH VU THUE XE

Quy tac gia:
- Xe may (type = MOTORBIKE): don gia tinh theo ngay. Thanh tien = don gia/ngay * so ngay.
- Xe trung chuyen (type = SHUTTLE): don gia tinh theo km. Thanh tien = don gia/km * so km.

File bo sung:
- Service.h / Service.cpp: mo ta dich vu va ham calculateCost(days, kilometers).
- Rental.h / Rental.cpp: mo ta yeu cau thue xe, luu don gia tai thoi diem dang ky va trang thai cho xac nhan/da xac nhan/tu choi.

Trang thai hien tai:
Day la cac lop mo hinh duoc bo sung vao project va da bien dich cung chuong trinh hien tai bang g++ -std=c++11.
Cac lop nay chua duoc noi vao menu Admin/Nhan vien/Khach hang, chua co luu doc services.txt/rentals.txt, va chua duoc tich hop vao hoa don checkout. Chua the coi day la ban hoan chinh cua cac yeu cau quy trinh moi.

Bien dich:
g++ -std=c++11 main.cpp User.cpp Hotel.cpp Room.cpp Booking.cpp Invoice.cpp Review.cpp HotelSystem.cpp Service.cpp Rental.cpp -o hotel_app_new
