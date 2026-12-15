#include "phone_fixture.h"
#include "combat_profile.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
 assert(rpg::startPhoneService());for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 auto put=[](int tile,int pattern,int facing){for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();if(tile>=0){tiles[tile].match.kind=rpg::MatchKind::Known;tiles[tile].match.patternId=pattern;tiles[tile].match.facing=facing;}};
 put(32,1,0);put(22,10,rpg::combatDirection(rpg::trialGeometry(),22,18));
 std::string state=call(HTTP_GET,"/api/state",{},keys[0]).body;const auto boot=field(state,"boot");
 auto refresh=[&](){state=call(HTTP_GET,"/api/state",{},keys[0]).body;};
 auto save=[&](const char* suffix){if(argc>1)std::ofstream(std::string(argv[1])+suffix)<<state;};save(".setup");
 auto action=[&](const char* cmd){return Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(state.substr(state.find("\"combat\":")),"revision"))},{"action",cmd},{"actor","1"}};};
 auto layout=[&](){auto a=action("skill-layout");a["slot1"]="1";a["slot2"]="0";a["slot3"]="10";a["slot4"]="0";a["slot5"]="0";a["slot6"]="11";return a;};
 assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation","0"},{"level","3"}},keys[0]).status==200);refresh();save(".playing");
 auto args=layout();const auto before=state;
 assert(call(HTTP_POST,"/api/combat/action",args,keys[1]).status==403);refresh();assert(state.find("\"order\":[1,11,10,0,0,0]")!=std::string::npos);
 for(const char* bad:{"2","12","-1","0x11"}){auto a=args;a["slot6"]=bad;assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==400);}
 {auto a=args;a["slot2"]="11";assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==400);}
 {auto a=args;a.erase("slot6");assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==400);}
 {auto a=args;a["slot6"]="0";assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==400);}
 {auto a=args;a["boot"]="old-boot";assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==409);}
 {auto a=args;a["generation"]="999";assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==409);}
 assert(call(HTTP_POST,"/api/combat/action",args,keys[0]).status==200);refresh();save(".layout");
 assert(state.find("\"order\":[1,0,10,0,0,11]")!=std::string::npos);
 assert(number(state.substr(state.find("\"combat\":")),"ap")==number(before.substr(before.find("\"combat\":")),"ap"));
 assert(number(state.substr(state.find("\"combat\":")),"round")==number(before.substr(before.find("\"combat\":")),"round"));
 assert(number(state,"damageSequence")==0&&state.find("\"fullWeightReady\":false")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",args,keys[0]).status==409);
 auto breach=action("skill-preview");breach["skill"]="11";assert(call(HTTP_POST,"/api/combat/action",breach,keys[0]).status==200);refresh();save(".breach");
 assert(call(HTTP_POST,"/api/combat/action",layout(),keys[0]).status==409);
 put(18,1,rpg::combatDirection(rpg::trialGeometry(),18,22));refresh();save(".landed");
 assert(state.find("\"fullWeightReady\":true")!=std::string::npos&&state.find("\"cooldowns\":[0,0,0,0,0,0,0,0,0,0,3]")!=std::string::npos);
 auto swap=layout();swap["slot1"]="10";swap["slot3"]="1";
 assert(call(HTTP_POST,"/api/combat/action",swap,keys[0]).status==200);refresh();save(".cooldown");
 assert(state.find("\"fullWeightReady\":true")!=std::string::npos&&state.find("\"cooldowns\":[0,0,0,0,0,0,0,0,0,0,3]")!=std::string::npos&&number(state.substr(state.find("\"combat\":")),"ap")==1);
 assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();save(".restart");
 assert(state.find("\"order\":[10,0,1,0,0,11]")!=std::string::npos&&state.find("\"fullWeightReady\":false")!=std::string::npos);
 auto sword=action("skill-preview");sword["skill"]="1";assert(call(HTTP_POST,"/api/combat/action",sword,keys[0]).status==200);refresh();save(".timing");
 assert(call(HTTP_POST,"/api/combat/action",layout(),keys[0]).status==409);
 testClock()=number(state.substr(state.find("\"skills\":")),"starts")+7950;refresh();
 assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();save(".ended");
 auto start=Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"level","1"},{"slot1","0"},{"slot2","11"},{"slot3","0"},{"slot4","10"},{"slot5","0"},{"slot6","1"}};
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==200);refresh();save(".level1");
 assert(state.find("\"order\":[0,11,0,10,0,1]")!=std::string::npos&&state.find("\"breach\":false")!=std::string::npos);
 std::cout<<"Skill bar HTTP: all6 slots, strict IDs/duplicates/missing skill guards, owner/boot/generation/revision, no AP/CD/buff reset, active-skill block and restart passed\n";
}
