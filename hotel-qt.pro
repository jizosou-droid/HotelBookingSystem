QT += core gui widgets
CONFIG += c++17
CONFIG -= app_bundle

TARGET = hotel-qt
TEMPLATE = app

INCLUDEPATH += src \
               src/GUI \
               src/Models \
               src/Repositories \
               src/Services \
               src/Structure

SOURCES += src/main.cpp \
           src/GUI/mainwindow.cpp \
           src/Models/Booking.cpp \
           src/Models/Hotel.cpp \
           src/Models/Rental.cpp \
           src/Models/Review.cpp \
           src/Models/RideOrder.cpp \
           src/Models/Room.cpp \
           src/Models/Service.cpp \
           src/Models/User.cpp \
           src/Repositories/HotelSystem.cpp \
           src/Services/BookingService.cpp \
           src/Services/Invoice.cpp \
           src/Services/RoomService.cpp

HEADERS += src/GUI/mainwindow.h \
           src/Models/Booking.h \
           src/Models/Hotel.h \
           src/Models/Rental.h \
           src/Models/Review.h \
           src/Models/RideOrder.h \
           src/Models/Room.h \
           src/Models/Service.h \
           src/Models/User.h \
           src/Repositories/HotelSystem.h \
           src/Services/BookingService.h \
           src/Services/Invoice.h \
           src/Services/RoomService.h \
           src/Structure/NodeList.h \
           src/Structure/Queue.h \
           src/Structure/Stack.h
