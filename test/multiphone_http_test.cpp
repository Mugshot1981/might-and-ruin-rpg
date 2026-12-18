#define main retainedDungeonMain
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "dungeon_acceptance_test.cpp"
#pragma GCC diagnostic pop
#undef main
static void phone(int player){state=call(HTTP_GET,"/api/state",{},keys[player-1]).body;boot=field(state,"boot");}
static Args lobby(const char* type,Args extra={}){Args q={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(object(state,"session"),"lobbyRevision"))},{"action",type}};for(const auto& v:extra)q[v.first]=v.second;return q;}
static void players(int player,const char* type,Args extra={}){phone(player);const auto r=call(HTTP_POST,"/api/trial/players",lobby(type,extra),keys[player-1]);if(r.status!=200)std::cerr<<type<<": "<<r.body<<"\n";assert(r.status==200);phone(player);assert(yes(object(state,"quickTrial"),"enabled"));}
static void snapshot(const char* stage){for(int p=1;p<=2;++p){phone(p);save((std::string(".")+stage+".p"+std::to_string(p)).c_str());}}
static void combatAction(int player,int actor,const char* type,Args extra={}){phone(player);auto q=action(type);q["actor"]=std::to_string(actor);for(const auto& v:extra)q[v.first]=v.second;const auto r=call(HTTP_POST,"/api/combat/action",q,keys[player-1]);if(r.status!=200)std::cerr<<type<<": "<<r.body<<"\n";assert(r.status==200);phone(player);}
static void sandboxAction(int player,int actor,const char* type,Args extra={}){phone(player);auto q=action(type);q["actor"]=std::to_string(actor);for(const auto& v:extra)q[v.first]=v.second;assert(call(HTTP_POST,"/api/sandbox/action",q,keys[player-1]).status==200);phone(player);}
static Args launch(int heroes=2){return {{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"players","2"},{"heroes",std::to_string(heroes)},{"owner1","1"},{"owner2","2"}};}
static void ownView(int p){phone(p);assert(number(object(state,"session"),"me")==unsigned(p)&&number(object(combat(),"talents"),"actor")==unsigned(p)&&number(object(combat(),"equipment"),"actor")==unsigned(p));}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}phone(1);save(".initial");phone(2);assert(number(object(state,"session"),"controllers")==0&&number(object(state,"session"),"me")==0);
 players(1,"count",{{"count","2"}});snapshot("waiting");assert(number(object(state,"session"),"controllers")==1&&number(object(state,"session"),"me")==0);
 auto bad=lobby("join",{{"position","2"}});bad["revision"]="0";assert(call(HTTP_POST,"/api/trial/players",bad,keys[1]).status!=200);
 bad=lobby("join",{{"position","2"}});bad["revision"]=std::to_string(number(object(state,"session"),"lobbyRevision")-1);assert(call(HTTP_POST,"/api/trial/players",bad,keys[1]).status==409);
 bad=lobby("join",{{"position","2"}});bad["boot"]="old-boot";assert(call(HTTP_POST,"/api/trial/players",bad,keys[1]).status!=200);
 phone(1);const auto waiting=object(state,"session");assert(call(HTTP_POST,"/api/dungeon/start",launch(),keys[0]).status==409);phone(1);assert(object(state,"session")==waiting);
 assert(call(HTTP_POST,"/api/trial/players",lobby("count",{{"count","2"}}),keys[1]).status==403);
 players(2,"join",{{"position","2"}});const auto revision=number(object(state,"session"),"lobbyRevision");players(2,"join",{{"position","2"}});assert(number(object(state,"session"),"lobbyRevision")==revision);snapshot("joined");
 assert(call(HTTP_POST,"/api/trial/players",lobby("join",{{"position","2"}}),keys[2]).status!=200);assert(call(HTTP_POST,"/api/trial/players",lobby("join",{{"position","3"}}),keys[2]).status!=200);
 phone(1);auto q=launch();q["owner2"]="1";assert(call(HTTP_POST,"/api/dungeon/start",q,keys[0]).status!=200);q=launch();assert(call(HTTP_POST,"/api/dungeon/start",q,keys[1]).status!=200);assert(call(HTTP_POST,"/api/dungeon/start",q,keys[0]).status==200);refresh();snapshot("dungeon-place");
 assert(call(HTTP_POST,"/api/trial/players",lobby("join",{{"position","3"}}),keys[2]).status!=200);placeRoom();snapshot("dungeon-ready");ownView(1);ownView(2);
 phone(2);auto wrong=action("end-turn");wrong["actor"]="1";assert(call(HTTP_POST,"/api/combat/action",wrong,keys[1]).status==403);combatAction(1,1,"end-turn");assert(number(combat(),"active")==2);snapshot("dungeon-turn2");combatAction(2,2,"end-turn");
 combatAction(1,1,"stop");phone(1);q=launch();q["count"]="1";q["monster1"]="9";q["active1"]="0";assert(call(HTTP_POST,"/api/sandbox/start",q,keys[0]).status==200);for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();
 const auto g=rpg::trialGeometry();const int h=18,m=rpg::skillStep(g,h,0),h2=rpg::skillStep(g,m,1);put(h,1,0);put(h2,3,rpg::skillDirection(g,h2,m));refresh();put(m,12,3);refresh();snapshot("sandbox-paused");
 sandboxAction(1,1,"level",{{"level","6"}});combatAction(1,1,"talent-learn",{{"talent","1"}});sandboxAction(2,2,"level",{{"level","6"}});for(const char* id:{"9","24","24","24","8","10"})combatAction(2,2,"talent-learn",{{"talent",id}});snapshot("sandbox-built");ownView(1);ownView(2);
 state=call(HTTP_GET,"/api/state",{{"hero","1"}},keys[1]).body;assert(number(object(combat(),"talents"),"actor")==2);state=call(HTTP_GET,"/api/state",{{"hero","2"}},keys[0]).body;assert(number(object(combat(),"talents"),"actor")==1);
 sandboxAction(1,1,"resume");combatAction(1,1,"skill-preview",{{"skill","1"}});testClock()=number(object(combat(),"skills"),"starts")+200;combatAction(1,1,"skill-hit",{{"occurred",std::to_string(testClock())}});combatAction(1,1,"end-turn");assert(number(combat(),"active")==2);
 combatAction(2,2,"skill-preview",{{"skill","12"}});put(-1,12,0);refresh();put(m,12,3);refresh();snapshot("sun-one");
 for(int ray=1;ray<=3;++ray){phone(2);const auto starts=number(object(combat(),"skills"),"starts");testClock()=starts+1200;phone(2);auto tap=action("skill-hit");tap["actor"]="2";tap["occurred"]=std::to_string(testClock());tap["run"]=std::to_string(starts);assert(call(HTTP_POST,"/api/combat/action",tap,keys[0]).status==403);assert(call(HTTP_POST,"/api/combat/action",tap,keys[1]).status==200);snapshot(ray==1?"sun-two":ray==2?"sun-three":"sun-hit");}
 ownView(2);assert(number(object(combat(),"skills"),"actor")==0&&number(combat(),"ap")==1);combatAction(1,1,"stop");
 phone(1);const auto stopped=object(state,"session");assert(call(HTTP_POST,"/api/trial/players",lobby("count",{{"count","1"}}),keys[0]).status!=200);phone(1);assert(object(state,"session")==stopped);
 players(1,"count",{{"count","2"}});snapshot("reopened");assert(number(object(state,"session"),"heroCount")==0);players(2,"leave");snapshot("left");players(1,"count",{{"count","1"}});phone(1);save(".solo");q=launch();q["players"]="1";q["owner2"]="1";assert(call(HTTP_POST,"/api/dungeon/start",q,keys[0]).status==200);phone(1);assert(number(object(state,"session"),"controllers")==1&&state.find("\"controller\":2")==std::string::npos);save(".solo-start");
 std::cout<<"Multi-phone HTTP: fresh guest/count/join/occupied/owner guards, both modes with separate personal banks, real two-owner turns/casts, denied cross-owner taps, stable identity, reopen/leave and one-phone/two-hero compatibility passed\n";
}
