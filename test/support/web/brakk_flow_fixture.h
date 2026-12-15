#pragma once
#include "phone_fixture.h"
#include "combat_profile.h"
#include "trial_skills.h"

namespace {
std::string state,boot,output;
uint32_t number(const std::string& body,const char* name){
  const auto key=std::string("\"")+name+"\":";const auto at=body.find(key);
  assert(at!=std::string::npos);return std::stoul(body.substr(at+key.size()));
}
std::string object(const std::string& body,const char* name){
  const auto key=std::string("\"")+name+"\":{";auto at=body.find(key);assert(at!=std::string::npos);
  at+=key.size()-1;int depth=0;bool quoted=false,escaped=false;
  for(auto end=at;end<body.size();++end){const char c=body[end];
    if(quoted){if(escaped)escaped=false;else if(c=='\\')escaped=true;else if(c=='"')quoted=false;}
    else if(c=='"')quoted=true;
    else if(c=='{')++depth;
    else if(c=='}'&&!--depth)return body.substr(at,end-at+1);
  }assert(false);return "";
}
std::string combat(){return object(state,"combat");}
std::string growth(){return object(combat(),"progression");}
std::string sequence(){return object(combat(),"minions");}
std::string hero(){return combat().substr(combat().find("\"units\":[{\"id\":1"));}
std::string enemy(){auto units=combat().substr(combat().find("\"units\":["));return units.substr(units.find("{\"id\":2"));}
void refresh(){state=call(HTTP_GET,"/api/state",{},keys[0]).body;}
void save(const char* suffix){if(!output.empty())std::ofstream(output+suffix)<<state;}
Args action(const char* name){return {{"boot",boot},{"generation",std::to_string(number(state,"generation"))},
  {"revision",std::to_string(number(combat(),"revision"))},{"action",name},{"actor","1"}};}
void put(int tile,int pattern,int facing){
  for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();
  if(tile>=0){auto& m=tiles[tile].match;m.kind=rpg::MatchKind::Known;m.patternId=pattern;m.facing=facing;}
}
void followAI(){
  if(combat().find("\"pending\":{")!=std::string::npos){const auto p=object(combat(),"pending");
    put(int(number(p,"tile"))-1,10,number(p,"facing"));
  }
  testClock()+=700;refresh();
}
void ownTurn(){
  for(int n=0;n<100&&field(combat(),"phase")=="playing"&&number(combat(),"active")!=1;++n)followAI();
  if(field(combat(),"phase")!="playing"||number(combat(),"active")!=1){save(".turn-failure");std::cerr<<"ownTurn stopped: "<<field(combat(),"phase")<<" HP="<<number(hero(),"hp")<<" XP="<<number(growth(),"xp")<<"\n";}
  assert(field(combat(),"phase")=="playing"&&number(combat(),"active")==1);
}
void hit(){
  ownTurn();
  if(combat().find("\"echo\":{")!=std::string::npos){testClock()+=1100;refresh();}
const int from=number(hero(),"tile")-1,to=number(enemy(),"tile")-1;
  const int direction=rpg::skillDirection(rpg::trialGeometry(),from,to);assert(direction>=0);
  if(int(number(hero(),"facing"))!=direction){put(from,1,direction);refresh();}
  const int distance=rpg::skillDistance(rpg::trialGeometry(),from,to);
  if(distance>3){
    // Let the real melee AI close in; no artificial damage or position changes.
    assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();ownTurn();hit();return;
  }
  auto start=action("skill-preview");start["skill"]=distance>1?"10":"1";
  const auto started=call(HTTP_POST,"/api/combat/action",start,keys[0]);
  if(started.status==409&&distance>1){
    refresh();assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();hit();return;
  }
  if(started.status!=200){save(".hit-failure");std::cerr<<started.body<<"\n";}
  assert(started.status==200);refresh();
  const auto run=object(combat(),"skills");const auto begins=number(run,"starts");bool green=false;
  for(uint32_t elapsed=0;elapsed<2400&&!green;elapsed+=25){
    testClock()=begins+elapsed;refresh();const auto& led=rpg::lastOverlay.tiles[to].leds[0];
    green=led.green>=245&&led.red>=50&&led.red<=70&&led.blue>=80;
  }
  assert(green); // Act on the actual production LED grade, including the random Sword start.
  auto strike=action("skill-hit");strike["occurred"]=std::to_string(testClock());
  assert(call(HTTP_POST,"/api/combat/action",strike,keys[0]).status==200);refresh();
  const bool earned=combat().find("\"progression\":{")!=std::string::npos;
  const auto xp=earned?number(growth(),"xp"):0;
  assert(call(HTTP_POST,"/api/combat/action",strike,keys[0]).status==409);refresh();
  if(earned)assert(number(growth(),"xp")==xp);
  if(field(combat(),"phase")=="playing"&&combat().find("\"motion\":{")!=std::string::npos){
    const auto motion=object(object(combat(),"skills"),"motion");
    if(number(motion,"talent")==3){put(number(motion,"tile")-1,10,number(motion,"facing"));refresh();}
  }
  if(field(combat(),"phase")=="playing"&&number(combat(),"active")==1){
    assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();
  }
}
}
