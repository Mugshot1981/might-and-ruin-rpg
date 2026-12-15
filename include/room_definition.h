#pragma once
#include <stdint.h>

namespace rpg {
struct RoomCell {int8_t x,y;};
struct RoomDoor {int8_t x,y;uint8_t facing;};
struct RoomDefinition {
  const char* id;
  const char* name;
  const RoomCell* floor;
  uint16_t floorCount;
  const RoomDoor* doors;
  uint8_t doorCount;
};
bool roomContains(const RoomDefinition& room,int x,int y);
uint64_t roomBoardMask(const RoomDefinition& room);
const RoomDefinition& trialRoom();
const RoomDefinition& dungeonVisualRoom(uint8_t index);
}
