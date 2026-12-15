#include "phone_fixture.h"
#include "combat_profile.h"
#include "trial_skills.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
 assert(rpg::startPhoneService());for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 auto put=[](int tile,int pattern,int facing){for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();if(tile>=0){tiles[tile].match.kind=rpg::MatchKind::Known;tiles[tile].match.patternId=pattern;tiles[tile].match.facing=facing;}};
 put(32,1,0);put(22,10,rpg::combatDirection(rpg::trialGeometry(),22,18));
 std::string state=call(HTTP_GET,"/api/state",{},keys[0]).body;const auto boot=field(state,"boot");
 auto save=[&](const char* suffix){if(argc>1)std::ofstream(std::string(argv[1])+suffix)<<state;};save(".setup");
 auto generation=[&](){return std::to_string(number(state,"generation"));};
 auto action=[&](const char* cmd){return Args{{"boot",boot},{"generation",generation()},{"revision",std::to_string(number(state.substr(state.find("\"combat\":")),"revision"))},{"action",cmd},{"actor","1"}};};
 auto refresh=[&](){state=call(HTTP_GET,"/api/state",{},keys[0]).body;};
 auto start=Args{{"boot",boot},{"generation",generation()},{"level","2"},{"weapon","0"}};
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==200);refresh();
 assert(state.find("\"maxHp\":200")!=std::string::npos); // Missing Practice defaults must fail here.
 assert(state.find("\"practice\":true")!=std::string::npos&&state.find("\"order\":[1,11,10,0,0,0]")!=std::string::npos);
 assert(number(state.substr(state.find("\"combat\":")),"active")==1);save(".playing");
 const auto stableRevision=number(state.substr(state.find("\"combat\":")),"revision");
 for(auto& t:tiles){if(t.match.kind==rpg::MatchKind::Empty)t.fresh=false;}refresh();save(".uncertainpath");
 assert(number(state.substr(state.find("\"combat\":")),"revision")==stableRevision&&state.find("\"uncertain-path\"")!=std::string::npos);
 for(auto& t:tiles){t.fresh=true;}refresh();save(".steadypath");assert(number(state.substr(state.find("\"combat\":")),"revision")==stableRevision);
 testClock()+=10000;refresh();assert(state.find("\"hp\":84")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();
 assert(number(state.substr(state.find("\"combat\":")),"active")==1&&state.find("\"hp\":84")!=std::string::npos);
 auto breach=action("skill-preview");breach["skill"]="11";assert(call(HTTP_POST,"/api/combat/action",breach,keys[0]).status==200);refresh();save(".breach");
 put(18,1,rpg::combatDirection(rpg::trialGeometry(),18,22));refresh();save(".landed");assert(state.find("\"ap\":1")!=std::string::npos);
 for(int i=0;i<3;++i){assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();assert(number(state.substr(state.find("\"combat\":")),"active")==1);}
 auto sword=action("skill-preview");sword["skill"]="1";assert(call(HTTP_POST,"/api/combat/action",sword,keys[0]).status==200);refresh();
 testClock()=number(state.substr(state.find("\"skills\":")),"starts")+7950;refresh();assert(state.find("\"hp\":192")!=std::string::npos);
 const auto restart=action("restart");
 assert(call(HTTP_POST,"/api/brakk/restart",restart,keys[1]).status!=200);
 assert(call(HTTP_POST,"/api/brakk/restart",restart,keys[0]).status==200);refresh();save(".restart");
 assert(state.find("\"hp\":200")!=std::string::npos&&state.find("\"hp\":84")!=std::string::npos&&state.find("\"damageSequence\":0")!=std::string::npos);
 assert(state.find("\"tile\":19")!=std::string::npos&&state.find("\"ap\":2")!=std::string::npos);
 assert(call(HTTP_POST,"/api/brakk/restart",restart,keys[0]).status==409);
 tiles[18].fresh=false;refresh();assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==409);tiles[18].fresh=true;refresh();
 put(6,10,3);refresh();assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();assert(state.find("\"tile\":7")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();
 for(const char* bad:{"0","41","201","-1","200x"}){auto args=Args{{"boot",boot},{"generation",generation()},{"raiderHp",bad}};assert(call(HTTP_POST,"/api/brakk/start",args,keys[0]).status==400);}
 auto combat=Args{{"boot",boot},{"generation",generation()},{"level","3"},{"weapon","1"},{"practice","0"},{"raiderHp","100"},{"slot1","11"},{"slot2","10"},{"slot3","1"}};
 auto invalid=combat;invalid["slot3"]="11";assert(call(HTTP_POST,"/api/brakk/start",invalid,keys[0]).status==400);
 assert(call(HTTP_POST,"/api/brakk/start",combat,keys[0]).status==200);refresh();save(".combat");
 assert(state.find("\"practice\":false")!=std::string::npos&&state.find("\"maxHp\":100")!=std::string::npos&&state.find("\"order\":[11,10,1,0,0,0]")!=std::string::npos);
 if(number(state.substr(state.find("\"combat\":")),"active")==1){assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();}
 assert(number(state.substr(state.find("\"combat\":")),"active")==2); // Combat must retain the real AI activation.
 assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();
 put(0,1,0);put(36,10,3);refresh();
 assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation",generation()},{"level","2"}},keys[0]).status==200);refresh();save(".nolanding");
 assert(state.find("\"no-landing\"")==std::string::npos); // Breach can now rush even when every enemy is distant.
 // The same recognized pieces may start on every physical hex; piece10 never means T10.
 for(int origin=0;origin<37;++origin){const int enemy=(origin+17)%37;put(origin,1,0);put(enemy,10,3);refresh();
  auto reply=call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]);if(reply.status!=200)std::cerr<<"Restart origin "<<origin<<": "<<reply.status<<" "<<reply.body<<"\n";assert(reply.status==200);refresh();
  auto units=state.substr(state.find("\"units\":[{\"id\":1"));assert(number(units,"tile")==uint32_t(origin+1));
  auto target=units.substr(units.find("{\"id\":2"));assert(number(target,"tile")==uint32_t(enemy+1));
 }
 std::cout<<"Brakk test lab: default Practice/200HP, normal AP/cooldowns, real hit, reset/current positions, certainty/owner/stale refusal, fixed settings and retained AI passed\n";
}
