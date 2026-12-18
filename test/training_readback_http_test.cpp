#define main retainedDungeonMain
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "dungeon_acceptance_test.cpp"
#pragma GCC diagnostic pop
#undef main
static void sandboxCommand(const char* name){const auto r=call(HTTP_POST,"/api/sandbox/action",action(name),keys[0]);assert(r.status==200);refresh();}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");save(".setup");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 Args start={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"},{"owner1","1"},{"count","1"},{"monster1","9"},{"active1","1"}};
 assert(call(HTTP_POST,"/api/sandbox/start",start,keys[0]).status==200);refresh();put(18,1,0);refresh();const auto g=rpg::trialGeometry();put(rpg::skillStep(g,18,0),12,3);refresh();save(".paused");
 assert(number(enemy(),"maxHp")==50000&&number(enemy(),"hp")==50000);assert(object(state,"sandbox").find("\"active\":false")!=std::string::npos);
 auto enable=action("dummy");enable["actor"]="2";enable["active"]="1";assert(call(HTTP_POST,"/api/sandbox/action",enable,keys[0]).status!=200);
 sandboxCommand("resume");save(".ready");act("skill-preview",{{"skill","1"}});testClock()=number(object(combat(),"skills"),"starts")+600;refresh();act("skill-hit",{{"occurred",std::to_string(testClock())}});save(".damage");
 const auto hp=number(enemy(),"hp");assert(hp<50000&&hp>49000);assert(number(combat(),"lightRemainingMs")==1000);
 testClock()+=500;refresh();save(".half");assert(number(combat(),"lightRemainingMs")==500&&number(enemy(),"hp")==hp);
 testClock()+=500;refresh();save(".finished");assert(number(combat(),"lightRemainingMs")==0&&number(enemy(),"hp")==hp);
 testClock()+=3000;refresh();save(".late");assert(number(combat(),"lightRemainingMs")==0);
 put(rpg::skillStep(g,18,3),1,0);refresh();save(".move");
 sandboxCommand("pause");put(18,1,0);refresh();sandboxCommand("reset");save(".reset");assert(number(enemy(),"hp")==50000);
 sandboxCommand("resume");act("skill-preview",{{"skill","1"}});testClock()=number(object(combat(),"skills"),"starts")+600;refresh();act("skill-hit",{{"occurred",std::to_string(testClock())}});save(".second-damage");assert(number(combat(),"damageSequence")==1&&number(enemy(),"hp")<50000);
 std::cout<<"Training/readback HTTP: Sandbox-only50000HP forced passive, denied activation, immediate real damage, diminishing light deadline/no replay and reset passed\n";
}
