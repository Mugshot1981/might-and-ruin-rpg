#include "phone_fixture.h"
#include "combat_profile.h"
#include "trial_skills.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
 assert(rpg::startPhoneService());
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 auto put=[](int tile,int pattern,int facing){for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();tiles[tile].match.kind=rpg::MatchKind::Known;tiles[tile].match.patternId=pattern;tiles[tile].match.facing=facing;};
 put(32,1,0);put(22,10,rpg::skillDirection(rpg::trialGeometry(),22,18));
 auto state=call(HTTP_GET,"/api/state",{},keys[0]).body;auto boot=field(state,"boot");
 auto start=[&](const std::string& level,const std::string& weapon){return Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"level",level},{"weapon",weapon},{"practice","0"},{"raiderHp","40"}};};
 for(const char* bad:{"0","7","-1","2x","4294967296"})assert(call(HTTP_POST,"/api/brakk/start",start(bad,"0"),keys[0]).status==400);
 assert(call(HTTP_POST,"/api/brakk/start",start("2","2"),keys[0]).status==400);
 assert(call(HTTP_GET,"/api/state").body.find("\"controllers\":0")!=std::string::npos);
 for(int level=1;level<=6;++level)for(int upgrade=0;upgrade<=1;++upgrade){
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;
  assert(call(HTTP_POST,"/api/brakk/start",start(std::to_string(level),std::to_string(upgrade)),keys[0]).status==200);
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;
  assert(state.find("\"brakk\":{\"level\":"+std::to_string(level)+",\"upgraded\":"+(upgrade?"true":"false"))!=std::string::npos);
  assert(state.find("\"maxHp\":"+std::to_string(76+4*level))!=std::string::npos);
  auto hero=state.substr(state.find("\"units\":[{\"id\":1"));hero.resize(hero.find("\"threats\""));
  assert(number(hero,"damage")==uint32_t(upgrade?22:20)&&number(hero,"armor")==40&&number(hero,"ward")==10);
  auto same=start("1","0");assert(call(HTTP_POST,"/api/brakk/start",same,keys[0]).status==409);
  auto combat=state.substr(state.find("\"combat\":"));Args stop={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat,"revision"))},{"action","stop"}};
  assert(call(HTTP_POST,"/api/combat/action",stop,keys[1]).status!=200);
  assert(call(HTTP_POST,"/api/combat/action",stop,keys[0]).status==200);
 }
 // Produce an actual API fixture with an owned active hero; initiative remains the existing roll.
 for(int attempt=0;attempt<12;++attempt){
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;
  assert(call(HTTP_POST,"/api/brakk/start",start("3","1"),keys[0]).status==200);
  state=call(HTTP_GET,"/api/state",{},keys[0]).body;auto combat=state.substr(state.find("\"combat\":"));
  if(number(combat,"active")==1)break;
  assert(call(HTTP_POST,"/api/combat/action",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat,"revision"))},{"action","stop"}},keys[0]).status==200);
 }
 assert(number(state.substr(state.find("\"combat\":")),"active")==1);
 if(argc>1)std::ofstream(std::string(argv[1])+".level3")<<state;
 auto action=[&](const char* command){return Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(state.substr(state.find("\"combat\":")),"revision"))},{"actor","1"},{"action",command},{"skill","11"}};};
 auto breach=action("skill-preview");assert(call(HTTP_POST,"/api/combat/action",breach,keys[1]).status!=200);
 assert(call(HTTP_POST,"/api/combat/action",breach,keys[0]).status==200);
 assert(call(HTTP_POST,"/api/combat/action",breach,keys[0]).status==409);
 state=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(state.find("\"phase\":\"breach\"")!=std::string::npos);
 if(argc>1)std::ofstream(std::string(argv[1])+".breach")<<state;
 put(18,1,rpg::skillDirection(rpg::trialGeometry(),18,22));state=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(state.find("\"fullWeightReady\":true")!=std::string::npos&&state.find("\"ap\":1")!=std::string::npos);
 assert(rpg::lastAttackWasBreach&&!rpg::lastAttackWasFaultline); // Real Breach effect selects its own clip.
 if(argc>1)std::ofstream(std::string(argv[1])+".landed")<<state;
 std::cout<<"Brakk progression HTTP: all twelve profiles, strict bounds, owner/stale/locked protection and physical-only Breach passed\n";
}
