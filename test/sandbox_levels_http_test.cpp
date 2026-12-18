#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
WebServer::Response sandboxRequest(const char* type,Args extra={},const char* key=keys[0]){auto q=action(type);for(const auto& v:extra)q[v.first]=v.second;return call(HTTP_POST,"/api/sandbox/action",q,key);}
void sandboxOk(const char* type,Args extra={}){const auto r=sandboxRequest(type,extra);if(r.status!=200)std::cerr<<type<<": "<<r.body<<"\n";assert(r.status==200);refresh();}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 assert(call(HTTP_POST,"/api/sandbox/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","2"},{"count","1"},{"monster1","6"},{"active1","0"}},keys[0]).status==200);refresh();put(18,1,1);put(11,3,0);refresh();put(19,12,4);refresh();
 const auto initialAp=number(combat(),"ap");
 sandboxOk("level",{{"actor","1"},{"level","6"}});save(".level6");assert(number(object(combat(),"talents"),"level")==6&&number(object(combat(),"talents"),"points")==6);assert(number(object(combat(),"progression"),"xp")==120);
 for(int id:{1,17,17,17,7,9}){act("talent-learn",{{"actor","1"},{"talent",std::to_string(id)}});}assert(number(object(combat(),"talents"),"spent")==6&&number(object(combat(),"talents"),"points")==0);
 sandboxOk("level",{{"actor","2"},{"level","3"}});act("talent-learn",{{"actor","2"},{"talent","9"}});
 sandboxOk("level",{{"actor","1"},{"level","3"}});save(".reset3");assert(number(object(combat(),"talents"),"spent")==0&&number(object(combat(),"talents"),"points")==3);assert(!hasTalent(1)&&!hasTalent(7)&&!hasTalent(9));assert(number(combat(),"ap")==initialAp);assert(number(unit(1),"hp")==80&&number(unit(1),"maxHp")==88);
 state=call(HTTP_GET,"/api/state",{{"hero","2"}},keys[0]).body;save(".otherHero");assert(number(object(combat(),"talents"),"spent")==1&&number(object(combat(),"talents"),"points")==2);refresh();
 const auto revision=number(combat(),"revision");for(const char* bad:{"0","66","-1","2x"})assert(sandboxRequest("level",{{"actor","1"},{"level",bad}}).status!=200);
 assert(sandboxRequest("level",{{"actor","1"},{"level","2"}},keys[1]).status==403);assert(number(combat(),"revision")==revision);
 sandboxOk("resume");assert(field(object(state,"sandbox"),"stage")=="playing");sandboxOk("level",{{"actor","1"},{"level","2"}});save(".live2");assert(number(object(combat(),"talents"),"level")==2&&number(object(combat(),"talents"),"points")==2&&number(combat(),"ap")==initialAp);
 act("talent-learn",{{"actor","1"},{"talent","9"}});assert(hasTalent(9));
 act("stop");assert(call(HTTP_POST,"/api/dungeon/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"}},keys[0]).status==200);refresh();for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();placeRoom();save(".dungeon");assert(number(object(combat(),"talents"),"level")==1&&number(object(combat(),"talents"),"points")==0);assert(sandboxRequest("level",{{"actor","1"},{"level","6"}}).status!=200);
 std::cout<<"Sandbox levels: real during-play level choice, reset/budget, own hero isolation, no HP/AP refill, strict owner/range/stale guards and fresh Dungeon isolation passed\n";
}
