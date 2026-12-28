#include "BookingService.h"
#include <cstdio>
#include <ctime>

bool BookingService::isFutureCalendarDate(const std::string &date) {
  int d = 0, m = 0, y = 0;
  if (std::sscanf(date.c_str(), "%d/%d/%d", &d, &m, &y) != 3 ||
      date.size() != 10 || date[2] != '/' || date[5] != '/')
    return false;

  tm t = {};
  t.tm_mday = d;
  t.tm_mon = m - 1;
  t.tm_year = y - 1900;
  t.tm_isdst = -1;
  time_t candidate = std::mktime(&t);
  if (candidate == (time_t)-1)
    return false;

  tm check = *std::localtime(&candidate);
  if (check.tm_mday != d || check.tm_mon != m - 1 ||
      check.tm_year != y - 1900)
    return false;

  time_t now = std::time(0);
  tm today = *std::localtime(&now);
  today.tm_hour = 0;
  today.tm_min = 0;
  today.tm_sec = 0;
  today.tm_isdst = -1;
  return candidate >= std::mktime(&today) + 24 * 60 * 60;
}

std::time_t BookingService::arrivalDeadline(const std::string &date) {
  int d = 0, m = 0, y = 0;
  if (std::sscanf(date.c_str(), "%d/%d/%d", &d, &m, &y) != 3 || d < 1 ||
      d > 31 || m < 1 || m > 12 || y < 1900)
    return 0;

  tm t = {};
  t.tm_mday = d;
  t.tm_mon = m - 1;
  t.tm_year = y - 1900;
  t.tm_hour = 0;
  t.tm_min = 0;
  t.tm_sec = 0;
  t.tm_isdst = -1;
  time_t start = std::mktime(&t);
  if (start == (time_t)-1)
    return 0;
  return start + 24 * 60 * 60;
}

bool BookingService::shouldCancel(const Booking &booking, std::time_t now) {
  std::time_t deadline = arrivalDeadline(booking.getArrivalDate());
  return booking.isActive() && !booking.isCheckedIn() && deadline > 0 &&
         now >= deadline;
}
