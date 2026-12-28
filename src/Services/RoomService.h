#ifndef ROOM_SERVICE_H
#define ROOM_SERVICE_H

#include "Booking.h"
#include "NodeList.h"
#include "Room.h"

class RoomService {
public:
  static void syncAvailability(NodeList<Room *> &rooms,
                               NodeList<Booking *> &bookings);
};

#endif
