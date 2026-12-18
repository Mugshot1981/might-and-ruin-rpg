#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
WebServer::Response change(const char* type,Args extra={}){auto q=action(type);for(const auto& v:extra)q[v.first]=v.second;return call(HTTP_POST,"/api/sandbox/action",q,keys[0]);}
void ok(const char* type,Args extra={}){const auto r=change(type,extra);assert(r.status==200);refresh();}
void move(uint8_t bag){act("item-move",{{"from",std::to_string(bag)},{"fromBag","1"},{"to","12"},{"toBag","0"}});}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 assert(call(HTTP_POST,"/api/sandbox/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","2"},{"count","1"},{"monster1","6"},{"active1","0"}},keys[0]).status==200);refresh();put(18,1,1);put(11,3,0);refresh();put(19,12,4);refresh();
 ok("item",{{"item","23"}});ok("item",{{"item","13"}});move(1);ok("resume");save(".live");
 act("skill-preview",{{"skill","1"}});assert(field(object(combat(),"skills"),"phase")=="aim");put(-1,12,4);refresh();put(19,12,4);refresh();const auto starts=number(object(combat(),"skills"),"starts");assert(field(object(combat(),"skills"),"phase")=="timing");
 move(2);save(".bowChanged");assert(number(combat(),"ap")==2&&number(object(combat(),"skills"),"starts")==starts);assert(yes(object(combat(),"skills"),"ranged"));assert(object(combat(),"equipment").find("\"weaponDamage\":24")!=std::string::npos);
 testClock()=starts+1200;act("skill-hit",{{"occurred",std::to_string(testClock())}});save(".bowHit");assert(number(unit(3),"hp")==36&&number(combat(),"ap")==1);
 ok("item",{{"item","9"}});assert(number(combat(),"ap")==1);assert(change("item",{{"item","2"}}).status!=200);
 auto q=action("item-move");q["actor"]="1";q["from"]="2";q["fromBag"]="0";q["to"]="4";q["toBag"]="1";const auto bad=call(HTTP_POST,"/api/combat/action",q,keys[0]);assert(bad.status!=200);
 act("end-turn");assert(number(combat(),"active")==2);move(2);move(2);assert(number(combat(),"active")==2);act("end-turn",{{"actor","2"}});assert(number(combat(),"active")==1);
 testClock()+=1100;refresh();ok("pause");put(rpg::skillStep(rpg::trialGeometry(),18,1),12,4);refresh();ok("resume");act("skill-preview",{{"skill","1"}});assert(!yes(object(combat(),"skills"),"ranged"));const auto meleeStarts=number(object(combat(),"skills"),"starts");move(1);assert(number(object(combat(),"equipment"),"weaponDamage")==20);testClock()=meleeStarts+8000;refresh();save(".meleeHit");assert(number(unit(3),"hp")==26&&number(combat(),"ap")==1);
 std::cout<<"Sandbox weapons: real live/in-flight swaps preserve original bow/melee damage, icon/timing/AP/cooldown and owned gear, no armor grant or combat reset\n";
}
