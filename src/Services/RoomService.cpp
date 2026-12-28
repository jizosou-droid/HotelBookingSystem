#include "RoomService.h"

void RoomService::syncAvailability(NodeList<Room *> &rooms,
                                   NodeList<Booking *> &bookings) {
  for (int i = 0; i < rooms.size(); i++) {
    Room *room = rooms.get(i);
    bool occupied = false;
    for (int j = 0; j < bookings.size(); j++) {
      Booking *booking = bookings.get(j);
      if (booking->isActive() && !booking->isCheckedOut() &&
          booking->getHotelID() == room->getHotelID() &&
          booking->getRoomNumber() == room->getNumber()) {
        occupied = true;
        break;
      }
    }
    room->setAvailable(!occupied);
  }
}
