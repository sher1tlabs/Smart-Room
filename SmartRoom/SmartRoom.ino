#include "RoomBuilder.h"

Station station;

void setup() {
  buildRoom(station);
  station.begin();
}

void loop() { station.loop(millis()); }
