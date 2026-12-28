#ifndef BOOKING_SERVICE_H
#define BOOKING_SERVICE_H

#include "Booking.h"
#include <ctime>
#include <string>

class BookingService {
public:
  static bool isFutureCalendarDate(const std::string &date);
  static std::time_t arrivalDeadline(const std::string &date);
  static bool shouldCancel(const Booking &booking, std::time_t now);
};

#endif
