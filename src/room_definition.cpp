#include "room_definition.h"
#include "bord.h"

namespace rpg {
bool roomContains(const RoomDefinition& room,int x,int y) {
  if(!room.floor)return false;
  for(uint16_t i=0;i<room.floorCount;++i)
    if(room.floor[i].x==x && room.floor[i].y==y)return true;
  return false;
}
uint64_t roomBoardMask(const RoomDefinition& room) {
  uint64_t mask=0;
  for(uint8_t t=0;t<NUM_TEGELS;++t)
    if(roomContains(room,bordX[t],bordY[t]))mask|=uint64_t(1)<<t;
  return mask;
}
const RoomDefinition& trialRoom() {
  // The example keeps all existing physical combat positions usable.
  // Continuations outside this board section are visible context, not extra tiles.
  static RoomCell floor[NUM_TEGELS+4];
  static bool initialized=false;
  if(!initialized) {
    for(uint8_t t=0;t<NUM_TEGELS;++t)floor[t]={int8_t(bordX[t]),int8_t(bordY[t])};
    floor[NUM_TEGELS]={0,-8};floor[NUM_TEGELS+1]={0,-10};
    floor[NUM_TEGELS+2]={0,8};floor[NUM_TEGELS+3]={0,10};
    initialized=true;
  }
  static const RoomDoor doors[]={{0,-6,0},{0,6,3}};
  static const RoomDefinition room={"board-room-01","De oefenkamer",floor,NUM_TEGELS+4,doors,2};
  return room;
}
}
