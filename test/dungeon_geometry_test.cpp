#include "dungeon_definition.h"
#include <cassert>
#include <iostream>
using namespace rpg;
int main(){
 const auto& a=dungeonRoom(0);const auto& b=dungeonRoom(1);
 assert(a.valid&&b.valid&&__builtin_popcountll(a.floor)==19&&__builtin_popcountll(b.floor)==23);
 assert(__builtin_popcountll(a.walkable)==17&&__builtin_popcountll(b.walkable)==19);
 assert(a.tile(10)==18&&a.tile(11)==15&&a.heroes[0]==10&&a.heroes[3]==17&&a.exit==26);
 assert(b.tile(6)==28&&b.tile(8)==22&&b.tile(11)==21&&b.tile(13)==15&&b.heroes[3]==2);
 const uint8_t workersA[]={1,1,2,3},workersB[]={1,1,2,2},guardsB[]={1,2,2,3};
 for(uint8_t n=1;n<=4;++n){const auto x=dungeonPopulation(0,n),y=dungeonPopulation(1,n);assert(x.workers==workersA[n-1]&&!x.guardians);assert(y.workers==workersB[n-1]&&y.guardians==guardsB[n-1]);assert(n+y.workers+y.guardians+y.workers<=COMBAT_MAX_UNITS);}
 assert(!dungeonPopulation(0,0).valid&&!dungeonPopulation(1,5).valid&&!dungeonPopulation(2,1).valid);
 // Removing the cart alone opens this otherwise valid three-hex ray.
 auto clear=a;clear.walkable=clear.floor;assert(dungeonVisible(clear,a.tile(18),0,a.tile(6)));
 assert(!dungeonVisible(a,a.tile(18),0,a.tile(6)));
 // The adjacent rear hex is detected, a farther rear hex is not.
 const int origin=a.tile(2),rear=a.tile(6),far=a.tile(11);
 assert(dungeonVisible(clear,origin,0,rear));assert(!dungeonVisible(clear,origin,0,far));assert(dungeonVisible(clear,origin,3,far));
 assert(dungeonVisible(a,a.tile(6),0,a.tile(2)));
 // All initial hero positions are legal, distinct and outside the cart/table mask.
 for(const auto* room:{&a,&b}){uint64_t used=0;for(int t:room->heroes){assert(t>=0&&(room->walkable&(uint64_t(1)<<t))&&!(used&(uint64_t(1)<<t)));used|=uint64_t(1)<<t;}assert(__builtin_popcountll(room->gather)==4&&!(room->gather&room->blocked));}
 auto noTables=b;noTables.walkable=noTables.floor;assert(dungeonVisible(noTables,b.tile(5),2,b.tile(7)));assert(!dungeonVisible(b,b.tile(5),2,b.tile(7))); // The sorting tables occlude the cross-room ray.
 std::cout<<"Dungeon geometry: actual physical mapping,19/23floor, cart/table collision, 1–4hero populations, rear adjacency, blocked LOS and legal distinct starts/gather passed\n";
}
