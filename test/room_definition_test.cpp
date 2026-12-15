#include "room_definition.h"
#include "bord.h"
#include "support/combat_fixture.h"

using namespace rpg;
int main() {
  const auto& room=trialRoom();
  require(room.floorCount==41,"The example contains the physical floor and complete hex continuations");
  require(roomBoardMask(room)==(uint64_t(1)<<TILE_COUNT)-1,"Existing physical start and move positions stay usable");
  for(uint16_t i=0;i<room.floorCount;++i) {
    require((room.floor[i].x-room.floor[i].y)%2==0,"Each floor cell belongs to the physical hex lattice");
    for(uint16_t j=0;j<i;++j)require(room.floor[i].x!=room.floor[j].x || room.floor[i].y!=room.floor[j].y,"Floor cells are unique");
  }
  for(uint8_t i=0;i<room.doorCount;++i) {
    const auto& d=room.doors[i];require(d.facing<6,"Door direction exists");
    require(roomContains(room,d.x,d.y) && roomContains(room,d.x+richtingDX[d.facing],d.y+richtingDY[d.facing]),
            "An opening joins two complete adjacent floor cells");
  }
  const RoomCell smallFloor[]={{0,0},{0,-2},{1,-1}};
  const RoomDefinition small={"small","Small room",smallFloor,3,nullptr,0};
  const auto mask=roomBoardMask(small);
  require(mask==((uint64_t(1)<<18)|(uint64_t(1)<<25)|(uint64_t(1)<<22)),"A smaller room maps to the correct physical tile IDs");
  CombatFixture f;auto geometry=trialGeometry();geometry.allowed=mask;CombatEngine engine(geometry);
  require(engine.start(f.seeds,3,123,f.board,0)==CombatError::Invalid,"A drawn outside tile cannot become a legal combat placement");
  require(!roomContains(small,0,2) && roomContains(small,1,-1),"Room membership has the same meaning for drawing and movement");
  std::cout<<"Room definition checks: whole hexes, extensions, openings and shared placement mask passed\n";
}
