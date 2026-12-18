#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
Args config(uint8_t heroes=1){return {{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes",std::to_string(heroes)},{"count","2"},{"monster1","5"},{"active1","0"},{"monster2","6"},{"active2","0"}};}
void command(const char* name,Args extra={}){auto q=action(name);for(const auto& p:extra)q[p.first]=p.second;const auto r=call(HTTP_POST,"/api/sandbox/action",q,keys[0]);if(r.status!=200)std::cerr<<name<<": "<<r.body<<"\n";assert(r.status==200);refresh();}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");save(".setup");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 auto start=config(2);assert(call(HTTP_POST,"/api/sandbox/start",start,keys[0],false).status==403);assert(call(HTTP_POST,"/api/sandbox/start",start,keys[0]).status==200);refresh();save(".placing");
 put(18,1,0);put(11,3,0);refresh();put(19,12,3);refresh();assert(object(state,"sandbox").find("\"pattern\":12")!=std::string::npos);put(12,4,3);refresh();save(".paused");
 assert(field(object(state,"sandbox"),"stage")=="paused"&&yes(object(combat(),"talents"),"canLearn"));
 command("level",{{"actor","1"},{"level","9"}});for(int talent:{9,24,24,24,8,10,11}){assert(call(HTTP_POST,"/api/combat/action",action("talent-learn"),keys[1]).status!=200);act("talent-learn",{{"talent",std::to_string(talent)}});}
 save(".build");const auto first=object(combat(),"talents");state=call(HTTP_GET,"/api/state",{{"hero","2"}},keys[0]).body;save(".hero2");assert(number(object(combat(),"talents"),"actor")==2&&number(object(combat(),"talents"),"spent")==0);refresh();
 command("talent-remove",{{"talent","8"}});assert(!hasTalent(8)&&!hasTalent(11));save(".removed");
 command("item",{{"item","23"}});const auto slots=object(combat(),"inventory");assert(slots.find("23")!=std::string::npos);save(".item");
 const auto revision=number(combat(),"revision");auto bad=action("resume");bad["revision"]=std::to_string(revision-1);assert(call(HTTP_POST,"/api/sandbox/action",bad,keys[0]).status==409);
 command("dummy",{{"actor","3"},{"active","1"}});save(".active");command("resume");save(".playing");
 assert(yes(object(combat(),"talents"),"canLearn")&&!yes(object(combat(),"equipment"),"canChange")&&yes(object(combat(),"equipment"),"canChangeWeapons"));
 assert(call(HTTP_POST,"/api/sandbox/action",action("item"),keys[1]).status==403);command("pause");command("reset");save(".reset");assert(yes(object(combat(),"talents"),"canLearn"));
 assert(call(HTTP_POST,"/api/sandbox/start",start,keys[0]).status==409);
 act("stop");assert(!yes(object(state,"sandbox"),"active"));assert(call(HTTP_POST,"/api/sandbox/action",action("pause"),keys[0]).status!=200);
 assert(call(HTTP_POST,"/api/dungeon/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"}},keys[0]).status==200);refresh();
 for(auto& t:tiles){t.match=rpg::PatternMatch();}refresh();placeRoom();save(".dungeon");assert(number(object(combat(),"talents"),"spent")==0&&number(object(combat(),"talents"),"points")==0&&!yes(object(state,"sandbox"),"active"));
 // Every registered monster can be instantiated and activated through the same HTTP flow.
 for(uint8_t monster=5;monster<=rpg::monsterCount();++monster){auto q=config(1);q["count"]="1";q["monster1"]=std::to_string(monster);q["active1"]="1";assert(call(HTTP_POST,"/api/sandbox/start",q,keys[0]).status==200);for(auto& t:tiles){t.match=rpg::PatternMatch();}refresh();const auto geometry=rpg::trialGeometry();const int h=18,m=rpg::skillStep(geometry,h,1);put(h,1,1);refresh();put(m,12,4);refresh();command("resume");act("end-turn");testClock()+=700;refresh();save((".monster"+std::to_string(monster)).c_str());}
 // Full unit capacity must still stream completely within the repaired 4096-byte budget.
 for(uint8_t heroes:{1,4}){
  auto q=config(heroes);q["count"]=std::to_string(12-heroes);for(int n=0;n<12-heroes;++n){q["monster"+std::to_string(n+1)]=std::to_string(5+n%4);q["active"+std::to_string(n+1)]="0";}
  assert(call(HTTP_POST,"/api/sandbox/start",q,keys[0]).status==200);for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();
  const uint8_t patterns[]={1,3,2,4};uint16_t taken=0;int tile=0;for(int n=0;n<heroes;++n){taken|=uint16_t(1)<<patterns[n];put(tile++,patterns[n],0);}refresh();
  for(int pattern=1;pattern<=12;++pattern)if(!(taken&(uint16_t(1)<<pattern))){put(tile++,pattern,0);refresh();}
  assert(units().size()==12&&field(object(state,"sandbox"),"stage")=="paused");
  const auto full=call(HTTP_GET,"/api/state",{},keys[0]);testStringLimit()=4096;testStringPeak()=testStringFailures()=0;const auto limited=call(HTTP_GET,"/api/state",{},keys[0]);const auto peak=testStringPeak(),failures=testStringFailures();testStringLimit()=0;
  assert(limited.status==200&&limited.body==full.body&&failures==0&&peak<=4096&&limited.terminators==1);state=limited.body;save((".maximum"+std::to_string(heroes)).c_str());
  std::cout<<"Sandbox12units/"<<unsigned(heroes)<<"heroes: "<<limited.body.size()<<" bytes complete, peak String "<<peak<<"\n";
 }
 std::cout<<"Sandbox HTTP: real auto-detected12/4feet, owned multihero shared free builds, cascade removal, real item grants, pause/activation/reset, request guards and fresh Dungeon isolation passed\n";
}
