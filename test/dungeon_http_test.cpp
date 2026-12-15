#include "brakk_flow_fixture.h"
namespace {
std::string dungeon(){return object(combat(),"dungeon");}
void placeRoom(){for(int n=0;n<20&&field(dungeon(),"stage")=="place";++n){const auto p=object(dungeon(),"expected");const int pattern=number(p,"pattern"),tile=number(p,"tile")-1;const int face=p.find("\"facing\":null")!=std::string::npos?0:number(p,"facing");put(tile,pattern,face);refresh();}assert(field(dungeon(),"stage")=="explore"||field(dungeon(),"stage")=="combat");}
}
int main(int argc,char** argv){
 (void)&sequence;output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 auto start=Args{{"boot",boot},{"generation","0"},{"heroes","1"}};auto bad=start;bad["boot"]="obsolete";assert(call(HTTP_POST,"/api/dungeon/start",bad,keys[0]).status==409);
 assert(call(HTTP_POST,"/api/dungeon/start",start,keys[0]).status==200);refresh();save(".placing");assert(field(dungeon(),"stage")=="place");placeRoom();save(".explore");
 assert(combat().find("\"slots\":[24,null")!=std::string::npos&&combat().find("\"quantities\":[3,0")!=std::string::npos&&number(object(combat(),"equipment"),"ward")==0);
 const auto generation=number(state,"generation");assert(call(HTTP_POST,"/api/dungeon/start",start,keys[0]).status==409);refresh();assert(number(state,"generation")==generation);
 auto enter=action("dungeon-next");assert(call(HTTP_POST,"/api/combat/action",enter,keys[0]).status==409);refresh();
 // Actual exploration, physical workers and alarm/guardian follow in the extended acceptance flow.
 const auto view=call(HTTP_GET,"/api/state",{{"hero","1"}},keys[0]);assert(view.status==200&&view.body.find("\"viewActor\":1")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();for(auto& t:tiles)t.match=rpg::PatternMatch();
 refresh();save(".idle");auto party=start;party["generation"]=std::to_string(number(state,"generation"));party["heroes"]="4";assert(call(HTTP_POST,"/api/dungeon/start",party,keys[0]).status==200);refresh();placeRoom();save(".four-heroes");assert(number(combat(),"partySize")==4);
 const auto hero2=call(HTTP_GET,"/api/state",{{"hero","2"}},keys[0]);assert(hero2.status==200);const auto e=object(object(hero2.body,"combat"),"equipment");assert(number(e,"actor")==2&&number(e,"character")==2);if(!output.empty())std::ofstream(output+".hero2")<<hero2.body;
 auto unequip=action("item-move");unequip["actor"]="2";unequip["from"]="12";unequip["fromBag"]="0";unequip["to"]="1";unequip["toBag"]="1";assert(call(HTTP_POST,"/api/combat/action",unequip,keys[0]).status==200);refresh();
 const auto selected=call(HTTP_GET,"/api/state",{{"hero","2"}},keys[0]);const auto selectedCombat=object(selected.body,"combat");assert(number(object(selectedCombat,"equipment"),"weaponDamage")==0&&object(selectedCombat,"inventory").find("\"slots\":[24,1,")!=std::string::npos);assert(number(object(combat(),"equipment"),"weaponDamage")==20);if(!output.empty())std::ofstream(output+".hero2-changed")<<selected.body;
 std::cout<<"Dungeon HTTP: boot/generation/start/place, real starter potion inventory, stale replay and exit refusal, four hero setup and selected-character inspection passed\n";
}
