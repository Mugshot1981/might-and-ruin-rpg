#include "phone_fixture.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
  assert(rpg::startPhoneService());auto initial=call(HTTP_GET,"/api/state");const auto boot=field(initial.body,"boot");
  assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","1"},{"generation","0"}},keys[0]).status==200);
  auto lobby=[&](const char* action,const Args& extra=Args{}){auto current=call(HTTP_GET,"/api/state",{},keys[0]).body;Args a=extra;a["boot"]=boot;a["generation"]=std::to_string(number(current,"generation"));a["revision"]=std::to_string(number(current,"lobbyRevision"));a["action"]=action;return call(HTTP_POST,"/api/lobby/action",a,keys[0]);};
  assert(lobby("players",{{"count","1"}}).status==200);assert(lobby("characters").status==200);
  assert(lobby("choose",{{"character","1"}}).status==200);assert(lobby("choose",{{"character","2"}}).status==200);assert(lobby("confirm").status==200);
  assert(lobby("dungeon",{{"dungeon","solar-arcanist"}}).status==200);
  auto state=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(state.find("Solar Arcanist")!=std::string::npos);
  const auto generation=std::to_string(number(state,"generation"));
  for(auto& t:tiles)t.fresh=t.observed=t.calibrationReady=true;
  auto put=[](int t,int p,int f){tiles[t].match.kind=rpg::MatchKind::Known;tiles[t].match.patternId=p;tiles[t].match.facing=f;};
  put(11,1,0);put(14,3,1);put(18,11,3);
  auto action=[&](const char* name,const Args& extra=Args{}){auto current=call(HTTP_GET,"/api/state",{},keys[0]).body;Args a=extra;a["boot"]=boot;a["generation"]=generation;a["revision"]=std::to_string(number(current,"revision"));a["action"]=name;return call(HTTP_POST,"/api/combat/action",a,keys[0]);};
  assert(action("bind-start",{{"enemy","3"}}).status==200);
  assert(action("bind-confirm",{{"enemy","3"},{"tile","19"},{"pattern","11"}}).status==200);
  assert(action("start").status==200);
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;
  auto combat=state.substr(state.find("\"combat\":"));
  for(int n=0;n<40&&number(combat,"active")==3;++n){
    testClock()+=700;state=call(HTTP_GET,"/api/state",{},keys[0]).body;combat=state.substr(state.find("\"combat\":"));
    const auto marker=combat.find("\"motion\":{");
    if(marker!=std::string::npos){const auto m=combat.substr(marker);const int destination=number(m,"tile")-1;const int face=number(m,"facing");for(auto& t:tiles)if(t.match.patternId==11)t.match=rpg::PatternMatch();put(destination,11,face);}
  }
  const auto active=number(combat,"active");assert(active==1||active==2);
  assert(combat.find("\"maxHp\":12")!=std::string::npos&&combat.find("\"maxHp\":18")!=std::string::npos);
  const auto ap=number(combat,"ap");
  assert(action("skill-preview",{{"actor",std::to_string(active)},{"skill","2"}}).status==200);
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;combat=state.substr(state.find("\"combat\":"));assert(number(combat,"ap")==ap);
  const auto revision=std::to_string(number(combat,"revision"));
  assert(call(HTTP_POST,"/api/combat/action",{{"boot",boot},{"generation",generation},{"revision",revision},{"action","skill-start"},{"actor",std::to_string(active)},{"skill","2"}},keys[1]).status==403);
  assert(action("skill-start",{{"actor",std::to_string(active)},{"skill","2"}}).status==200);
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;combat=state.substr(state.find("\"combat\":"));
  const auto hitTime=number(combat,"starts")+200;testClock()=hitTime;
  assert(action("skill-hit",{{"actor",std::to_string(active)},{"occurred",std::to_string(hitTime)}}).status==200);
  auto clock=call(HTTP_GET,"/api/combat/clock",{},keys[0]);assert(clock.status==200&&number(clock.body,"now")==testClock());
  assert(action("health").status==200);state=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(state.find("\"health\":true")!=std::string::npos);
  assert(skillAudioCalls>0);
  if(argc>1)std::ofstream(argv[1])<<state;
  std::cout<<"Boss HTTP: personal party, explicit boss dungeon, physical links, preview/cast, ownership and clock passed\n";
}
