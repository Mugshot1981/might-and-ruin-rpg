#include "brakk_flow_fixture.h"
namespace {
std::string equipment(){return object(combat(),"equipment");}
std::string inventory(){return object(combat(),"inventory");}
Args use(){auto a=action("item-use");a["slot"]="1";a["item"]="24";return a;}
void face(){ownTurn();const int d=rpg::skillDirection(rpg::trialGeometry(),number(hero(),"tile")-1,number(enemy(),"tile")-1);if(int(number(hero(),"facing"))!=d){put(number(hero(),"tile")-1,1,d);refresh();}}
void beginShot(){face();auto a=action("skill-preview");a["skill"]="1";assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==200);refresh();save(".bow-aim");assert(field(object(combat(),"skills"),"phase")=="aim");const int tile=number(enemy(),"tile")-1,f=number(enemy(),"facing");put(-1,10,0);refresh();save(".bow-held");put(tile,10,f);refresh();save(".bow-trace");assert(field(object(combat(),"skills"),"phase")=="timing");}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 put(18,1,0);put(11,10,3);refresh();assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation","0"},{"progression","1"}},keys[0]).status==200);refresh();save(".playing");
 assert(number(equipment(),"version")==3);assert(inventory().find("\"quantities\":[1,3,0")!=std::string::npos);assert(inventory().find("\"slots\":[23,24,")!=std::string::npos);
 for(int n=0;n<12&&number(hero(),"hp")>60;++n){ownTurn();assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();ownTurn();}
 assert(number(hero(),"hp")<80);save(".wounded");const auto before=number(hero(),"hp"),ap=number(combat(),"ap");auto request=use();auto bad=request;bad["boot"]="obsolete";assert(call(HTTP_POST,"/api/combat/action",bad,keys[0]).status==409);assert(call(HTTP_POST,"/api/combat/action",request,keys[1]).status!=200);
 assert(call(HTTP_POST,"/api/combat/action",request,keys[0]).status==200);refresh();save(".healed");assert(number(hero(),"hp")==std::min(uint32_t(80),before+40)&&number(combat(),"ap")==ap-1&&inventory().find("\"quantities\":[1,2,0")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",request,keys[0]).status==409);refresh();
 assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();ownTurn();
 for(int killed=1;killed<=3;++killed){for(int n=0;n<14&&number(enemy(),"hp");++n){ownTurn();if(number(hero(),"hp")<35&&inventory().find("\"slots\":[23,24,")!=std::string::npos){assert(call(HTTP_POST,"/api/combat/action",use(),keys[0]).status==200);refresh();assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();ownTurn();}hit();}assert(!number(enemy(),"hp"));const int corpse=number(enemy(),"tile")-1;put(-1,10,0);testClock()+=1000;refresh();put(corpse,1,number(hero(),"facing"));refresh();if(killed<3){const auto spawn=sequence();put(number(spawn,"tile")-1,10,number(spawn,"facing"));refresh();}}
 assert(field(sequence(),"stage")=="rest");save(".rest");auto move=action("item-move");move["from"]="0";move["fromBag"]="1";move["to"]="12";move["toBag"]="0";assert(call(HTTP_POST,"/api/combat/action",move,keys[0]).status==200);refresh();save(".bow-equipped");assert(combat().find("caravan-shortbow-01.webp")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",action("next-wave"),keys[0]).status==200);refresh();const auto spawn=sequence();put(number(spawn,"tile")-1,10,number(spawn,"facing"));refresh();
 beginShot();const auto hp=number(enemy(),"hp"),starts=number(object(combat(),"skills"),"starts");testClock()=starts+1200;refresh();auto shot=action("skill-hit");shot["occurred"]=std::to_string(testClock());assert(call(HTTP_POST,"/api/combat/action",shot,keys[0]).status==200);refresh();save(".bow-shot");assert(number(enemy(),"hp")<hp);assert(call(HTTP_POST,"/api/combat/action",shot,keys[0]).status==409);refresh();
 beginShot();const auto remaining=number(enemy(),"hp");testClock()=number(object(combat(),"skills"),"starts")+3150;refresh();save(".bow-missed");assert(number(enemy(),"hp")==remaining&&combat().find("\"shotMiss\":true")!=std::string::npos);
 refresh();auto reset=call(HTTP_POST,"/api/brakk/new-test",action("new-test"),keys[0]);if(reset.status!=200){std::cerr<<reset.body<<"\n";save(".reset-failure");}assert(reset.status==200);refresh();save(".reset");assert(inventory().find("\"quantities\":[1,3,0")!=std::string::npos&&number(equipment(),"ward")==0);
 std::cout<<"Weapons HTTP: real kit/quantities, potion ownership/boot/revision/heal/AP, three actual kills/rest, bow equip, physical target lift/return, one-shot critical/timeout and fresh reset passed\n";
}
