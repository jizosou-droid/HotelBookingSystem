HOTEL CHAIN MANAGEMENT - C++ OOP (CAP NHAT)

1. Chuc nang
- Customer: xem khach san/phong, dat phong, huy booking (tru booking da check-in), xem lich su, danh gia sau check-in, vao hang doi.
- Khong con menu thanh toan va xem/xuat hoa don cho Customer.
- Booking ghi nhan thoi gian tao tu dong (ngay/thang/nam, gio/phut/giay), ngay du kien nhan phong do Customer nhap (dd/mm/yyyy) va trang thai check-in.
- Booking chua check-in se tu dong huy khi qua 72 gio (3 ngay) ke tu thoi diem dat; phong duoc mo lai.
- Admin: quan ly hotel, room, customer, booking; thong ke; danh gia; sua/xoa; quan ly dich vu va dang ky tai xe.
- Admin menu 12 quan ly dich vu, menu 13 dang ky tai khoan tai xe. Nhan vien phu trach check-in va checkout.
- Hoa don bao gom booking ID, khach, hotel, phong, gia, so dem, tong tien, thoi gian dat, thoi gian check-in va thoi gian xuat hoa don (dung lam moc checkout).
- Hoa don xuat ra console va file invoice_<booking ID>.txt.

2. Tai khoan mau
Admin: admin / 123
Customer: customer / 123

3. TXT
hotels.txt: MaKS|TenKhachSan|DiaChi
rooms.txt: SoPhong|MaKS|LoaiPhong|GiaMoiDem|TrangThai(1 trong, 0 dat)
customers.txt: TaiKhoan|MatKhau|HoTen|SoDienThoai
employees.txt: TaiKhoan|MatKhau|HoTen|SoDienThoai|MaKhachSanPhuTrach
drivers.txt: TaiKhoan|MatKhau|HoTen|DienThoai|MaKhachSanKhuVuc
bookings.txt (format moi): ID|TaiKhoan|MaKS|SoPhong|SoDem|TongTien|HieuLuc|DaCheckIn|UnixTimeDat|UnixTimeCheckIn|NgayDuKienNhanPhong|DaCheckout
reviews.txt: TaiKhoan|MaKS|SoPhong|SoSao|NhanXet

Thoi gian booking duoc luu theo Unix timestamp de tinh chinh xac han 72 gio.
Booking format cu (truoc khi cap nhat) duoc doc; moc 72 gio cho booking cu se bat dau tu lan chay cap nhat dau tien.

4. Bien dich va chay ban demo (g++ C++11)
- Windows: nhay dup `run_demo.bat`. File nay build tu source moi thanh `hotel_service_demo.exe` roi chay luon.
- Build thu cong: `g++ -std=c++11 -Wall -Wextra -pedantic main.cpp User.cpp Hotel.cpp Room.cpp Booking.cpp Invoice.cpp Review.cpp HotelSystem.cpp Service.cpp Rental.cpp RideOrder.cpp -o hotel_service_demo.exe`
- Chay thu cong: `./hotel_service_demo.exe` (Windows PowerShell) hoac `./hotel_service_demo` (Linux/macOS, bo duoi `.exe`).
- Chay tu thu muc project; cac file TXT va hoa don duoc doc/ghi trong thu muc nay.
\nQUY TAC CHECK-IN: Booking tu dong huy neu khach chua check-in sau 24 gio tinh tu 00:00 ngay nhan phong du kien (dd/mm/yyyy). Quy tac 72 gio tu luc dat booking da duoc bo.\nDINH DANG TIEN: cac muc hien thi tien dung dau cham tach hang nghin, vi du 1.000.000 VND.\n
CAP NHAT TAI KHOAN NHAN VIEN
- Dang nhap Admin mac dinh: admin / 123.
- Admin chon muc 10 de dang ky tai khoan nhan vien.
- Tai khoan nhan vien duoc luu trong employees.txt va dang nhap tu muc Dang nhap.
- Menu nhan vien gom xem booking, xac nhan check-in, xuat hoa don va phuc vu hang doi.
- Cac muc check-in, xuat hoa don va phuc vu hang doi da duoc go bo khoi menu Admin.
- Ngay nhan phong phai la ngay lich hop le trong tuong lai; tu dong huy neu qua 24 gio tu dau ngay nhan phong ma chua check-in.

DEMO DICH VU KHACH SAN
- Khach co mot muc "Dich vu khach san" gom thue xe may (ngay), o to tu lai (ngay), thue xe co tai xe rieng (tinh theo km), do an/uong tai phong, giat ui, spa, dat ban nha hang va tra phong muon.
- Don phong, do dung them, gui hanh ly va ho tro le tan nam trong muc rieng "Goi nhan vien". Khach chi goi duoc khi co booking dang check-in; app liet ke booking de khach chon.
- Trong "Goi nhan vien", khach co the chon nhieu muc trong mot lan: don phong, Do dung them (mot ma dich vu, chon nhieu mon trong mot yeu cau: khan uot 10.000 VND/cai, nuoc loc 10.000 VND/cai, bia 35.000 VND/cai, nuoc ngot 15.000 VND/cai, snack 20.000 VND/cai), gui hanh ly va ho tro le tan. Nhap so luong rieng cho tung mon; hoa don van tach tung mat hang.
- Cac yeu cau goi nhan vien duoc luu cho booking da check-in va hien trong hang doi dich vu cua nhan vien de xac nhan.
- Dich vu dua don san bay da tat; ban ghi cu van duoc giu de tuong thich voi rentals.txt cu.
- Khach chon booking va dich vu bang danh sach. Yeu cau thong thuong cho nhan vien duyet; dich vu nhan vien dat ho khach duoc xac nhan ngay.
- Tai xe la vai tro dang nhap rieng. Admin chon muc 13 de tao tai khoan va gan tai xe vao khu vuc mot khach san (vi du Da Nang hoac Hue). Tai xe dang nhap bang tai khoan rieng.
- Trong muc Dich vu, khach chon dat xe, chon khu vuc khach san va chieu di: tu khach san den diem khac hoac tu diem khac den khach san; sau do nhap diem con lai.
- Yeu cau thue xe co tai xe rieng khong hoi so gio. Khach chon chieu di va dia diem, sau do nhan vien duyet trong muc 5; co the nhap nhieu so thu tu mot lan, vi du `1 2`. Sau khi duyet, don moi xuat hien tren tai khoan tai xe cung khu vuc.
- Tai xe nhan don roi nhap so km thuc te khi hoan tat; chap nhan so nguyen hoac mot chu so thap phan, neu sai chuong trinh hoi nhap lai. Cuoc demo la 15.000 VND/km.
- Tien cuoc xe khong cong vao hoa don khach san; he thong ghi nhan rieng. Muc thanh toan tai xe hien "Dang cho nhan vien checkout" cho den khi booking checkout, sau do hien khoan 95% cho gui tai xe; 5% la doanh thu khach san.
- Khong checkout duoc booking neu chuyen xe gan booking do chua hoan tat. Hoa don liet ke rieng tung dich vu va tung chuyen xe.
- drivers.txt: TaiKhoan|MatKhau|HoTen|DienThoai|MaKhachSanKhuVuc.
- rides.txt: ID|BookingID|ServiceID|TrangThai(0 cho tai xe/1 da nhan/2 hoan tat)|TaiKhoanKhach|MaKhachSanKhuVuc|ChieuDi|DiemDenHoacDi|SoKm|GiaMoiKm|TongTien|TaiKhoanTaiXe|DaDuyet|BiTuChoi.
- services.txt va rentals.txt luu danh muc, yeu cau va lich su dich vu; cac loai thieu trong services.txt se duoc tu bo sung khi mo app.

CAP NHAT PHAN QUYEN TAI KHOAN
- Admin dang ky nhan vien bang muc 10 va chon mot khach san/khu vuc tu danh sach. Muc 14 xoa tai khoan nhan vien hoac tai xe; tai xe con chuyen dang xu ly hoac tien chua den buoc checkout se duoc giu lai.
- Khach san chi hien cho khach hang dat/xem phong khi co it nhat mot nhan vien dang phu trach. Xoa nhan vien cuoi cung cua khach san se tam dong khach san do tren danh sach khach.
- Khach hang, nhan vien, tai xe va admin co muc Cap nhat tai khoan de doi ho ten, so dien thoai va mat khau; bo trong mot truong de giu gia tri hien tai.
- Khach hang co the vao Dich vu khach san > Huy dich vu da dat. Yeu cau dich vu phong dang cho/da duyet va chuyen xe chua duoc tai xe nhan co the huy; yeu cau da checkout/da hoan tat khong hien trong danh sach huy.
