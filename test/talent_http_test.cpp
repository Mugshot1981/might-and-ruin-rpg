#include "brakk_flow_fixture.h"
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 put(18,1,rpg::skillDirection(rpg::trialGeometry(),18,11));put(11,10,rpg::skillDirection(rpg::trialGeometry(),11,18));refresh();save(".setup");
 auto start=Args{{"boot",boot},{"generation","0"},{"progression","1"}};
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==200);refresh();
 assert(combat().find("\"talents\":{")!=std::string::npos); // Real catalogue/ownership/point state is required.
 assert(number(object(combat(),"talents"),"points")==0);save(".playing");
 for(int killed=1;killed<=3;++killed){
  for(int n=0;n<10&&number(enemy(),"hp");++n)hit();
  assert(number(enemy(),"hp")==0);refresh();
  if(killed==3)break;
  put(-1,10,0);refresh();const auto next=sequence();assert(field(next,"stage")=="place");
  put(number(next,"tile")-1,10,number(next,"facing"));refresh();
 }
 assert(number(growth(),"xp")==24&&number(growth(),"points")==2&&number(growth(),"nextLevelXp")==48);
 const auto xpSequence=number(growth(),"sequence");
 auto missing=action("talent-learn");missing["talent"]="5";assert(call(HTTP_POST,"/api/combat/action",missing,keys[0]).status==409);refresh();assert(number(growth(),"points")==2);
 auto prerequisite=action("talent-learn");prerequisite["talent"]="2";assert(call(HTTP_POST,"/api/combat/action",prerequisite,keys[0]).status==409);refresh();
 auto root=action("talent-learn");root["talent"]="7";assert(call(HTTP_POST,"/api/combat/action",root,keys[0]).status==200);refresh();save(".point");assert(number(growth(),"points")==1);
 auto buy=action("talent-learn");buy["talent"]="2"; // Fracture now requires the purchased Faultline root.
 assert(call(HTTP_POST,"/api/combat/action",buy,keys[1]).status!=200);refresh();assert(number(growth(),"points")==1);
 assert(call(HTTP_POST,"/api/combat/action",buy,keys[0],false).status==403);refresh();assert(number(growth(),"points")==1);
 assert(call(HTTP_POST,"/api/combat/action",buy,keys[0]).status==200);refresh();save(".learned");
 assert(number(growth(),"points")==0&&number(growth(),"sequence")==xpSequence);
 assert(object(combat(),"talents").find("\"learned\":[2,7]")!=std::string::npos);
 assert(object(combat(),"brakk").find("\"breach\":false")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",buy,keys[0]).status==409);refresh();assert(number(growth(),"points")==0);
 buy=action("talent-learn");buy["talent"]="1";assert(call(HTTP_POST,"/api/combat/action",buy,keys[0]).status==409);refresh();
 assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();save(".restart");
 assert(object(combat(),"talents").find("\"learned\":[2,7]")!=std::string::npos&&number(growth(),"xp")==24);
 for(int n=0;n<200&&field(combat(),"phase")=="playing";++n){
  if(number(combat(),"active")==1){assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();}
  else followAI();
 }
 assert(field(combat(),"phase")=="lost"&&number(growth(),"xp")==24&&object(combat(),"talents").find("\"learned\":[2,7]")!=std::string::npos);save(".defeat");
 assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();
 ownTurn();auto fresh=action("new-test");assert(call(HTTP_POST,"/api/brakk/new-test",fresh,keys[0]).status==200);refresh();save(".fresh");
 assert(number(growth(),"xp")==0&&number(growth(),"points")==0&&object(combat(),"talents").find("\"learned\":[]")!=std::string::npos);
 // The central player journey must unlock an actual active skill, not only mark a passive node.
 // Let real defeat/restarts occur if this initiative/placement sequence is lethal; never fabricate HP or XP.
 for(int n=0;n<600&&number(growth(),"xp")<24;++n){
  const auto phase=field(combat(),"phase");
  if(phase=="lost"){assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();}
  else if(phase=="won"){put(-1,10,0);refresh();const auto next=sequence();assert(field(next,"stage")=="place");put(number(next,"tile")-1,10,number(next,"facing"));refresh();}
  else if(number(combat(),"active")==1)hit();
  else followAI();
 }
 assert(number(growth(),"xp")==24&&number(growth(),"points")==2);
 auto learnBreach=action("talent-learn");learnBreach["talent"]="1";assert(call(HTTP_POST,"/api/combat/action",learnBreach,keys[0]).status==200);refresh();save(".breach-learned");
 assert(number(growth(),"xp")==24&&number(growth(),"points")==1&&object(combat(),"brakk").find("\"breach\":true")!=std::string::npos);
 assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();ownTurn();save(".breach-ready");
 auto rush=action("skill-preview");rush["skill"]="11";assert(call(HTTP_POST,"/api/combat/action",rush,keys[0]).status==200);refresh();
 const int origin=number(hero(),"tile")-1;int landing=-1;
 for(int tile=0;tile<rpg::TILE_COUNT&&landing<0;++tile)if(rpg::skillDistance(rpg::trialGeometry(),origin,tile)==2&&tiles[tile].match.kind==rpg::MatchKind::Empty)landing=tile;
 assert(landing>=0);put(landing,1,number(hero(),"facing"));refresh();assert(int(number(hero(),"tile"))==landing+1&&number(combat(),"ap")==1);
 assert(call(HTTP_POST,"/api/brakk/new-test",action("new-test"),keys[0]).status==200);refresh();assert(number(growth(),"xp")==0);
 assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();
 put(18,1,rpg::skillDirection(rpg::trialGeometry(),18,11));put(11,10,rpg::skillDirection(rpg::trialGeometry(),11,18));refresh();
 auto prepared=Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"level","6"},{"practice","1"},{"raiderHp","200"}};
 assert(call(HTTP_POST,"/api/brakk/start",prepared,keys[0]).status==200);refresh();ownTurn();save(".practice");
 assert(number(object(combat(),"talents"),"points")==3); // Existing Breach + Full Weight presets remain spent.
 for(const char* id:{"2","3","4"}){auto learn=action("talent-learn");learn["talent"]=id;assert(call(HTTP_POST,"/api/combat/action",learn,keys[0]).status==200);refresh();}
 assert(number(object(combat(),"talents"),"points")==0);save(".combined");
 auto crack=action("skill-preview");crack["skill"]="10";assert(call(HTTP_POST,"/api/combat/action",crack,keys[0]).status==200);refresh();
 testClock()=number(object(combat(),"skills"),"starts")+380;refresh();
 auto slam=action("skill-hit");slam["occurred"]=std::to_string(testClock());assert(call(HTTP_POST,"/api/combat/action",slam,keys[0]).status==200);refresh();save(".upheaval");
 const auto displacement=object(object(combat(),"skills"),"motion");assert(number(displacement,"talent")==3&&number(displacement,"actor")==2);
 assert(number(enemy(),"hp")==183&&number(combat(),"ap")==1);
 put(number(displacement,"tile")-1,10,number(displacement,"facing"));refresh();save(".upheaval-placed");
 assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();save(".echo");
 assert(object(combat(),"talents").find("\"echo\":{")!=std::string::npos);
 testClock()+=1100;refresh();save(".aftershock");assert(number(enemy(),"hp")==175&&number(combat(),"ap")==2);
 assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();
 start["generation"]=std::to_string(number(state,"generation"));assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==200);refresh();
 assert(number(growth(),"xp")==0&&number(growth(),"points")==0&&object(combat(),"talents").find("\"learned\":[]")!=std::string::npos);
 std::cout<<"Talent HTTP: real earned point purchase, catalogue/prerequisites, owner/marker/revision/duplicate guards, no fake XP reward, retained restart, fresh reset and independent combined practice builds passed\n";
}
