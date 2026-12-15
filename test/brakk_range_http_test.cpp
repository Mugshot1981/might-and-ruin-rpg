#include "phone_fixture.h"
#include "combat_profile.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
 assert(rpg::startPhoneService());for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 auto put=[](int tile,int pattern,int facing){for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();if(tile>=0){tiles[tile].match.kind=rpg::MatchKind::Known;tiles[tile].match.patternId=pattern;tiles[tile].match.facing=facing;}};
 put(18,1,rpg::combatDirection(rpg::trialGeometry(),18,22));put(22,10,0);
 std::string state=call(HTTP_GET,"/api/state",{},keys[0]).body;const auto boot=field(state,"boot");
 auto refresh=[&](){state=call(HTTP_GET,"/api/state",{},keys[0]).body;};auto save=[&](const char* suffix){if(argc>1)std::ofstream(std::string(argv[1])+suffix)<<state;};save(".setup");
 auto action=[&](const char* cmd){return Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(state.substr(state.find("\"combat\":")),"revision"))},{"action",cmd},{"actor","1"}};};
 auto range=[&](const char* skill){auto a=action("skill-range");a["skill"]=skill;return a;};
 assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation","0"},{"level","3"}},keys[0]).status==200);refresh();save(".playing");
 auto preview=range("1");assert(call(HTTP_POST,"/api/combat/action",preview,keys[0]).status==200);refresh();save(".sword");
 assert(state.find("\"rangeView\":{\"actor\":1,\"skill\":1")!=std::string::npos&&state.find("\"tiles\":[23]")!=std::string::npos&&state.find("\"targets\":[23]")!=std::string::npos);
 const auto revision=number(state.substr(state.find("\"combat\":")),"revision"),round=number(state.substr(state.find("\"combat\":")),"round");
 for(int i=0;i<5;++i){assert(call(HTTP_POST,"/api/combat/action",preview,keys[0]).status==200);refresh();assert(number(state.substr(state.find("\"combat\":")),"revision")==revision&&number(state.substr(state.find("\"combat\":")),"round")==round&&number(state.substr(state.find("\"combat\":")),"ap")==2&&number(state,"damageSequence")==0);}
 assert(call(HTTP_POST,"/api/combat/action",range("1"),keys[1]).status==403);
 {auto a=range("2");assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==400);}
 {auto a=range("1");a["revision"]="0";assert(call(HTTP_POST,"/api/combat/action",a,keys[0]).status==409);}
 assert(call(HTTP_POST,"/api/combat/action",range("10"),keys[0]).status==200);refresh();save(".faultline");
 assert(call(HTTP_POST,"/api/combat/action",range("11"),keys[0]).status==200);refresh();save(".breach");assert(state.find("\"rangeView\":{\"actor\":1,\"skill\":11")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",range("0"),keys[0]).status==200);refresh();save(".clear");assert(state.find("\"rangeView\":null")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",range("11"),keys[0]).status==200);testClock()+=2001;refresh();save(".expired");assert(state.find("\"rangeView\":null")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",range("11"),keys[0]).status==200);
 auto rush=action("skill-preview");rush["skill"]="11";assert(call(HTTP_POST,"/api/combat/action",rush,keys[0]).status==200);refresh();save(".moving");
 assert(call(HTTP_POST,"/api/combat/action",range("1"),keys[0]).status==409);assert(state.find("\"rangeView\":null")!=std::string::npos);
 put(7,1,3);refresh();save(".landed");assert(state.find("\"ap\":1")!=std::string::npos&&state.find("\"fullWeightReady\":true")!=std::string::npos);
 testClock()+=1100;refresh();const auto cooled=number(state.substr(state.find("\"combat\":")),"revision");
 assert(call(HTTP_POST,"/api/combat/action",range("11"),keys[0]).status==200);refresh();save(".cooldown");assert(state.find("\"rangeView\":{\"actor\":1,\"skill\":11")!=std::string::npos&&state.find("\"cooldowns\":[0,0,0,0,0,0,0,0,0,0,3]")!=std::string::npos&&number(state.substr(state.find("\"combat\":")),"revision")==cooled);
 assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();save(".nextturn");assert(state.find("\"rangeView\":null")!=std::string::npos);
 auto stale=range("1");stale["generation"]="999";assert(call(HTTP_POST,"/api/combat/action",stale,keys[0]).status==409);
 std::cout<<"Range HTTP: non-casting owner/revision/generation guards, no AP/CD/revision/event changes, renew/close/expiry, bent Breach landing, cooldown inspection and turn cleanup passed\n";
}
