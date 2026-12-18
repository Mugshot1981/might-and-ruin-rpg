#define main retainedSortingAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";prepareClearedSorting();const auto& room=rpg::dungeonRoom(1);reach(room.tile(12));settle();assert(field(object(dungeon(),"interaction"),"kind")=="table-a");choose(true);save(".food-table");settle();assert(field(object(dungeon(),"interaction"),"kind")=="table-b");choose(true);save(".rope");settle();assert(yes(dungeon(),"rope"));
 // The removed sites can be crossed by accepted physical moves without puzzle prompts or rewards.
 for(int label:{4,1,12}){reach(room.tile(label));settle();const auto data=dungeon();assert(data.find("\"interaction\":null")!=std::string::npos);assert(yes(data,"rope"));}
 // Recover any carried food left on the ground using only accepted physical moves.
 for(int n=0;n<4;++n){const auto data=dungeon();const auto at=data.find("\"foodDrops\":[{");if(at==std::string::npos)break;const auto drop=object("{\"drop\":"+data.substr(at+13),"drop");reach(number(drop,"tile")-1);settle();}
 save(".secured");
 reach(room.exit);settle();assert(object(dungeon(),"interaction").find("Leave them behind?")==std::string::npos);choose(true);save(".complete");assert(field(dungeon(),"stage")=="complete"&&yes(dungeon(),"rope"));
 std::cout<<"Sorting HTTP: actual two-room combat, AP table searches, rope retained through former sites and exit, ground recovery and food conservation to4potential provisions passed\n";return 0;
}
