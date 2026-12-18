#define main dungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
void freshStart(uint8_t heroes){
 Args request={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes",std::to_string(heroes)}};
 const auto result=call(HTTP_POST,"/api/dungeon/start",request,keys[0]);assert(result.status==200);for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();placeRoom();
}
void eightUnitParty(){
 freshStart(4);reach(rpg::dungeonRoom(0).tile(14));choose(true);
 for(int n=0;n<160&&units().size()<8;++n){
  refresh();assert(field(combat(),"phase")=="playing");
  if(dungeon().find("\"expected\":{")!=std::string::npos){const auto p=object(dungeon(),"expected");save(".numbered-placement");put(number(p,"tile")-1,number(p,"pattern"),number(p,"facing"));refresh();continue;}
  if(combat().find("\"pending\":{")!=std::string::npos){const auto p=object(combat(),"pending");put(number(p,"tile")-1,number(unit(number(p,"actor")),"patternId"),number(p,"facing"));refresh();continue;}
  const auto k=object(combat(),"skills");if(k.find("\"motion\":{")!=std::string::npos){const auto m=object(k,"motion");put(number(m,"tile")-1,number(unit(number(m,"actor")),"patternId"),number(m,"facing"));refresh();continue;}
  const int actor=number(combat(),"active");if(actor>=1&&actor<=4&&field(combat(),"block")=="none"&&k.find("\"intent\":null")!=std::string::npos)act("end-turn",{{"actor",std::to_string(actor)}});
  testClock()+=700;refresh();
 }
 if(units().size()!=8){save(".party-failure");std::cerr<<"actors="<<units().size()<<" active="<<number(combat(),"active")<<" block="<<field(combat(),"block")<<"\n";}assert(units().size()==8);int alive=0;for(const auto& u:units())if(number(u,"hp"))++alive;assert(alive>=8);save(".party");
}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();freshStart(1);save(".explore");reach(rpg::dungeonRoom(0).tile(14));save(".cart");const auto q=object(dungeon(),"interaction");assert(field(q,"kind")=="cart");auto old=action("world-choice");old["interaction"]=std::to_string(number(q,"id"));old["yes"]="0";
 assert(call(HTTP_POST,"/api/combat/action",old,keys[1]).status!=200);refresh();assert(call(HTTP_POST,"/api/combat/action",old,keys[0]).status==200);refresh();for(int n=0;n<10;++n)refresh();assert(dungeon().find("\"interaction\":null")!=std::string::npos);save(".declined");assert(call(HTTP_POST,"/api/combat/action",old,keys[0]).status==409);refresh();
 eightUnitParty();std::cout<<"Dungeon world HTTP: actual cart question/owned No/no polling repeat/stale replay, numbered physical reinforcements and real four-hero eight-unit state passed\n";return 0;
}
