#include "support/web/phone_fixture.h"
#include "combat_http.h"
#include "bord.h"
#include <cstdlib>
static uint32_t number(const std::string& body,const char* name,size_t start=0) {
  const std::string key=std::string("\"")+name+"\":";
  const auto pos=body.find(key,start);assert(pos!=std::string::npos);
  return std::strtoul(body.c_str()+pos+key.size(),nullptr,10);
}
static void put(uint8_t pattern,int tile,int face) {
  for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();
  if(tile>=0) {auto& t=tiles[tile];t.match.kind=rpg::MatchKind::Known;t.match.patternId=pattern;t.match.facing=face;}
}
static void generic_profile_state(const char* output) {
  using namespace rpg;
  for(auto& t:tiles)t.match=PatternMatch();
  GameSession game;uint8_t controller=0;
  assert(game.join(keys[0],controller)==SessionError::Ok && game.create(1,0,2)==SessionError::Ok);
  for(uint8_t h=1;h<=2;++h) {
    put(h,h-1,0);assert(game.claim(1,1,h)==SessionError::Ok && game.beginBinding(1,1,h)==SessionError::Ok);
    assert(game.confirmBinding(1,1,h,h-1,h,tiles)==SessionError::Ok);
  }
  MobDefinition sentry=goblinWarriorProfile();sentry.type="stone-sentry";sentry.name="Stone \"Sentry\"\\watch\n";sentry.labelPrefix="S";
  for(auto& stats:sentry.partyStats)stats=CombatStats(175,7,9);
  const MobDefinition* mobs[]={&goblinWarriorProfile(),&sentry,&goblinWarriorProfile()};
  CombatTrial trial(EncounterDefinition{mobs,3});
  for(uint8_t i=0;i<3;++i)put(i+3,i+2,3);
  trial.update(game,tiles,0);
  for(uint8_t id=3;id<=5;++id) {
    assert(trial.bindStart(game,1,1,trial.engine().view().revision,id)==CombatError::Ok);
    assert(trial.bindConfirm(game,1,1,trial.engine().view().revision,id,id-1,id,tiles)==CombatError::Ok);
  }
  assert(trial.start(game,1,1,trial.engine().view().revision,123,tiles,0)==CombatError::Ok);
  WebServer server(81);CombatHttp adapter(server,game,trial,tiles,"1234567890abcdef1234567890abcdef");
  String json="{\"case\":\"mixed-profiles\"";adapter.appendState(json);json+='}';
  if(output){std::ofstream f(std::string(output)+".generic");f<<json.c_str();}
}
int main(int argc,char** argv) {
  for(auto& t:tiles)t.fresh=t.observed=t.calibrationReady=true;
  assert(rpg::startPhoneService());
  const auto first=call(HTTP_GET,"/api/state");const auto boot=field(first.body,"boot");
  assert(first.body.find("\"enemies\":[]")!=std::string::npos);
  for(int n=0;n<4;++n)assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[n]).status==200);
  auto session=[&](const char* key,Args body) {
    body["boot"]=boot;body["generation"]="1";return call(HTTP_POST,"/api/session/action",body,key);
  };
  assert(call(HTTP_POST,"/api/session/action",{{"action","create"},{"boot",boot},{"generation","0"},{"count","4"}},keys[0]).status==200);
  const int positions[]={11,14,15,21},faces[]={1,1,5,2};
  for(int n=0;n<4;++n) {
    const auto id=std::to_string(n+1);const auto* key=keys[n%2];put(n+1,positions[n],faces[n]);
    assert(session(key,{{"action","claim"},{"hero",id}}).status==200);
    assert(session(key,{{"action","bind-start"},{"hero",id}}).status==200);
    assert(session(key,{{"action","bind-confirm"},{"hero",id},{"tile",std::to_string(positions[n]+1)},{"pattern",id}}).status==200);
  }
  put(5,18,3);put(6,8,5);
  auto state=[&](){return call(HTTP_GET,"/api/state",{},keys[0]).body;};
  auto revision=[&](){const auto s=state();return std::to_string(number(s,"revision",s.find("\"combat\"")));};
  auto combat=[&](const char* key,Args body) {
    body["boot"]=boot;if(!body.count("generation"))body["generation"]="1";
    if(!body.count("revision"))body["revision"]=revision();
    return call(HTTP_POST,"/api/combat/action",body,key);
  };
  assert(combat(keys[0],{{"action","bind-start"}}).status==400);
  assert(combat(keys[0],{{"action","bind-start"},{"enemy","13"}}).status==400);
  assert(combat(keys[0],{{"action","bind-start"},{"enemy","1"}}).status==400);
  assert(combat(keys[1],{{"action","bind-start"},{"enemy","5"}}).status==403);
  assert(combat(keys[0],{{"action","bind-start"},{"enemy","5"}}).status==200);
  assert(combat(keys[0],{{"action","bind-start"},{"enemy","6"}}).status==409);
  assert(session(keys[0],{{"action","bind-start"},{"hero","1"}}).status==409);
  assert(combat(keys[0],{{"action","bind-confirm"},{"enemy","5"},{"tile","12"},{"pattern","1"}}).status==409);
  assert(combat(keys[0],{{"action","bind-confirm"},{"enemy","5"},{"tile","19"},{"pattern","5"}}).status==200);
  assert(combat(keys[0],{{"action","start"}}).status==409);
  assert(combat(keys[0],{{"action","bind-start"},{"enemy","6"}}).status==200);
  assert(combat(keys[0],{{"action","bind-cancel"},{"enemy","5"}}).status==409);
  assert(combat(keys[0],{{"action","bind-confirm"},{"enemy","6"},{"tile","19"},{"pattern","5"}}).status==409);
  assert(combat(keys[0],{{"action","bind-confirm"},{"enemy","6"},{"tile","9"},{"pattern","6"}}).status==200);
  for(int enemy=5;enemy<=6;++enemy) {
    assert(session(keys[0],{{"action","bind-start"},{"hero","1"}}).status==200);
    assert(session(keys[0],{{"action","bind-confirm"},{"hero","1"},{"tile",enemy==5?"19":"9"},{"pattern",std::to_string(enemy)}}).status==409);
    assert(session(keys[0],{{"action","bind-cancel"},{"hero","1"}}).status==200);
  }
  if(argc>1){std::ofstream f(std::string(argv[1])+".setup");f<<state();}
  assert(combat(keys[0],{{"action","start"},{"revision","42949672960"}}).status==400);
  assert(combat(keys[0],{{"action","start"},{"generation","0"}}).status==409);
  assert(combat(keys[1],{{"action","start"}}).status==403);
  const auto old=revision();assert(combat(keys[0],{{"action","start"}}).status==200);
  assert(combat(keys[0],{{"action","stop"},{"revision",old}}).status==409);
  assert(session(keys[0],{{"action","release"},{"hero","1"}}).status==409);
  assert(session(keys[0],{{"action","create"},{"count","2"}}).status==409);
  assert(call(HTTP_POST,"/api/led-test",{{"tile","1"}}).status==409);
  // Seek an actual initiative roll with H1 first; keep physical setup unchanged and do not simulate elapsed AI time.
  for(int n=0;n<128 && number(state(),"active",state().find("\"combat\""))!=1;++n) {
    assert(combat(keys[0],{{"action","stop"}}).status==200);
    assert(combat(keys[0],{{"action","start"}}).status==200);
  }
  auto s=state();const auto c=s.find("\"combat\"");assert(number(s,"active",c)==1);
  if(argc>1){std::ofstream f(argv[1]);f<<call(HTTP_GET,"/api/state",{},keys[1]).body;}
  const auto rev=revision();
  assert(combat(keys[1],{{"action","attack"},{"actor","1"},{"target","6"}}).status==403);
  assert(combat(keys[0],{{"action","attack"},{"actor","1"},{"target","1"}}).status==409);
  assert(combat(keys[0],{{"action","attack"},{"actor","1"},{"target","13"}}).status==400);
  assert(combat(keys[0],{{"action","attack"},{"actor","1"},{"target","6"},{"revision",rev}}).status==200);
  if(argc>1){std::ofstream f(std::string(argv[1])+".afterattack");f<<state();}
  assert(combat(keys[0],{{"action","attack"},{"actor","1"},{"target","6"},{"revision",rev}}).status==409);
  const auto after=revision();assert(combat(keys[1],{{"action","end-turn"},{"actor","1"}}).status==403);
  assert(combat(keys[0],{{"action","end-turn"},{"actor","1"},{"revision",after}}).status==200);
  assert(combat(keys[0],{{"action","end-turn"},{"actor","1"},{"revision",after}}).status==409);
  assert(combat(keys[0],{{"action","stop"}}).status==200);
  s=state();assert(s.find("\"heroCount\":4")!=std::string::npos && s.find("\"patternId\":6")!=std::string::npos);
  for(const char* key:keys)assert(s.find(key)==std::string::npos);
  assert(call(HTTP_GET,"/combat.js").status==200);
  assert(rpg::startPhoneService());assert(combat(keys[0],{{"action","start"}}).status==409);
  generic_profile_state(argc>1?argv[1]:nullptr);
  std::cout<<"Combat HTTP checks: mob list, selected target, separate Threat, auth, stale/duplicate actions and restart passed\n";
}
