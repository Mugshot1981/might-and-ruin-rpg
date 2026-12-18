#include "dungeon_definition.h"
#include "room_definition.h"
#include <initializer_list>
namespace rpg {
namespace {
int at(int q,int r){const auto g=trialGeometry();for(int t=0;t<TILE_COUNT;++t)if(g.x[t]==q&&g.y[t]==q+2*r)return t;return -1;}
void add(DungeonRoomDefinition& room,int q,int r){const int t=at(q,r);if(t<0||room.count>=23)return;room.cells[room.count++]=t;room.floor|=uint64_t(1)<<t;}
uint64_t labels(const DungeonRoomDefinition& room,std::initializer_list<uint8_t> values){uint64_t out=0;for(auto id:values){const int t=room.tile(id);if(t>=0)out|=uint64_t(1)<<t;}return out;}
void route(DungeonRoomDefinition& room,int index,std::initializer_list<uint8_t> steps,std::initializer_list<uint8_t> looks){auto& out=room.routes[index];for(auto id:steps)out.labels[out.count++]=id;int n=0;const auto g=trialGeometry();for(auto id:looks){out.facing[n]=combatDirection(g,room.tile(out.labels[n]),room.tile(id));++n;}}
struct Rooms {
 DungeonRoomDefinition values[2];
 Rooms(){
  auto& a=values[0];a.name="Cart Gate";
  for(int r=-2;r<=2;++r)for(int q=(-2>-r-2?-2:-r-2);q<=(2<-r+2?2:-r+2);++q)add(a,q,r);
  a.blocked=labels(a,{10,11});a.walkable=a.floor&~a.blocked;a.gather=labels(a,{3});a.exit=a.tile(3);
  const uint8_t heroesA[]={17,18,19,13},workersA[]={5,6,7};for(int n=0;n<4;++n)a.heroes[n]=a.tile(heroesA[n]);for(int n=0;n<3;++n)a.workers[n]=a.tile(workersA[n]);
  route(a,0,{5,4,1},{2,9,2});route(a,1,{6,2},{2,6});route(a,2,{7,3,7,12},{3,2,3,11});a.valid=a.count==19;
  auto& b=values[1];b.name="Sorting Alcove";
  for(int r=-2;r<=2;++r)for(int q=r==-2?-1:-2;q<=(r==2?1:2);++q)add(b,q,r);
  b.blocked=labels(b,{6,8,11,13});b.walkable=b.floor&~b.blocked;b.gather=labels(b,{2});b.exit=b.tile(2);
  for(int n=0;n<4;++n)b.heroes[n]=b.tile(20+n);
  b.workers[0]=b.tile(5);b.workers[1]=b.tile(9);b.guardians[0]=b.tile(7);b.guardians[1]=b.tile(2);b.guardians[2]=b.tile(3);
  route(b,0,{5,1,2,1},{6,6,6,6});route(b,1,{9,4,3,4},{8,8,8,8});b.valid=b.count==23;
 }
};
}
const DungeonRoomDefinition& dungeonRoom(uint8_t index){static const Rooms rooms;static const DungeonRoomDefinition empty;return index<2?rooms.values[index]:empty;}
DungeonPopulation dungeonPopulation(uint8_t room,uint8_t heroes){DungeonPopulation out;if(room>1||heroes<1||heroes>4)return out;static const uint8_t w[2][4]={{1,1,2,3},{1,1,2,2}},g[2][4]={{0,0,0,0},{1,2,2,3}};out.valid=true;out.workers=w[room][heroes-1];out.guardians=g[room][heroes-1];return out;}
CombatGeometry dungeonGeometry(const DungeonRoomDefinition& room){auto g=trialGeometry();g.allowed=room.walkable;g.effectFloor=room.floor;return g;}
bool dungeonVisible(const DungeonRoomDefinition& room,int origin,int facing,int target){
 if(!room.valid||facing<0||facing>5||origin<0||origin>=TILE_COUNT||target<0||target>=TILE_COUNT||origin==target)return false;
 const auto g=dungeonGeometry(room);const int distance=combatDistance(g,origin,target);if(distance<1||distance>3||!combatLine(g,origin,target,3))return false;
 if(distance==1)return true;
 const int dx=g.x[target]-g.x[origin],dy=g.y[target]-g.y[origin],dot=3*dx*g.dx[facing]+dy*g.dy[facing];return dot>0&&dot*dot>=3*dx*dx+dy*dy;
}
const RoomDefinition& dungeonVisualRoom(uint8_t index){
 struct Views {
  RoomCell cells[2][23];RoomDoor doors[2];RoomDefinition rooms[2];
  Views(){const auto g=trialGeometry();for(int n=0;n<2;++n){const auto& data=dungeonRoom(n);for(int k=0;k<data.count;++k)cells[n][k]={int8_t(g.x[data.cells[k]]),int8_t(g.y[data.cells[k]])};doors[n]={int8_t(g.x[data.exit]),int8_t(g.y[data.exit]),0};rooms[n]={n?"sorteernis-01":"karpoort-01",data.name,cells[n],data.count,&doors[n],1};}}
 };
 static const Views views;return views.rooms[index==1?1:0];
}

}
