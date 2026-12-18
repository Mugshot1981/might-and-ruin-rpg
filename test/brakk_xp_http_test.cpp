#include "brakk_flow_fixture.h"
int main(int argc,char** argv){
  output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
  for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
  put(18,1,0);put(11,10,3);refresh();save(".setup");
  Args start={{"boot",boot},{"generation","0"},{"progression","1"}};
  assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==200);refresh();
  assert(object(combat(),"brakk").find("\"progression\":true")!=std::string::npos);
  assert(number(growth(),"xp")==0&&number(growth(),"level")==1&&number(growth(),"points")==0);
  assert(number(enemy(),"maxHp")==40&&number(enemy(),"damage")==15);save(".playing");
  for(int killed=1;killed<=3;++killed){
    for(int attempts=0;attempts<10&&number(enemy(),"hp");++attempts)hit();
    assert(number(enemy(),"hp")==0);refresh();
    assert(number(growth(),"xp")==uint32_t(killed==3?24:0));
    assert(number(growth(),"level")==uint32_t(killed==3?2:1));
    assert(number(growth(),"points")==uint32_t(1+(killed==3)));
    assert(number(sequence(),"defeated")==uint32_t(killed));
    const auto hp=number(hero(),"hp"),xp=number(growth(),"xp");
    for(int n=0;n<8;++n){testClock()+=1000;refresh();assert(number(growth(),"xp")==xp);}
    if(killed==3){assert(field(sequence(),"stage")=="rest");save(".complete");break;}
    assert(field(sequence(),"stage")=="remove"&&rpg::fakeAmbience);save(killed==1?".kill1":".kill2");
    put(-1,10,0);refresh();assert(field(sequence(),"stage")=="place"&&rpg::fakeAmbience);save(".placement");
    const auto spawn=sequence();const int tile=number(spawn,"tile")-1,facing=number(spawn,"facing");
    put(tile,10,(facing+1)%6);refresh();assert(field(sequence(),"stage")=="place");
    put(tile,10,facing);tiles[tile].fresh=false;refresh();assert(field(sequence(),"stage")=="place");
    tiles[tile].fresh=true;tiles[0].match=tiles[tile].match;refresh();assert(field(sequence(),"stage")=="place");
    tiles[0].match=rpg::PatternMatch();put(tile,10,facing);refresh();
    assert(field(sequence(),"stage")=="fighting"&&field(combat(),"phase")=="playing");
    assert(number(enemy(),"hp")==40&&number(hero(),"hp")==hp&&number(growth(),"xp")==xp);save(".second");
  }
  assert(number(hero(),"maxHp")==84);
  auto events=combat().substr(combat().find("\"damageEvents\":["));events=events.substr(0,events.find(']'));
  for(auto at=events.find("\"actor\":2");at!=std::string::npos;at=events.find("\"actor\":2",at+1)){
    const auto hit=events.substr(at,events.find('}',at)-at);
    assert(hit.find("\"critical\":false")!=std::string::npos); // Reusing an old ring slot must not turn a normal AI hit into a crit.
  }
  assert(object(combat(),"brakk").find("\"breach\":false")!=std::string::npos);
  auto restart=action("restart");
  assert(call(HTTP_POST,"/api/brakk/restart",restart,keys[0]).status==200);refresh();save(".restart");
  assert(number(growth(),"xp")==24&&number(growth(),"points")==2&&number(growth(),"level")==2);
  assert(number(hero(),"hp")==84&&number(enemy(),"hp")==40&&number(sequence(),"defeated")==0);
  assert(call(HTTP_POST,"/api/brakk/restart",restart,keys[0]).status==409);
  // A real defeat must not rewind the character.
  for(int n=0;n<300&&field(combat(),"phase")=="playing";++n){
    if(number(combat(),"active")==1&&field(combat(),"block")=="none"){
      assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();
    }else followAI();
  }
  assert(field(combat(),"phase")=="lost");assert(number(growth(),"xp")==24&&number(growth(),"points")==2);save(".lost");
  // Prepared builds and passive Practice must neither overwrite nor farm earned character growth.
  assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();
  Args practice={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"level","3"},{"weapon","1"},{"practice","1"},{"raiderHp","40"}};
  assert(call(HTTP_POST,"/api/brakk/start",practice,keys[0]).status==200);refresh();save(".practice");
  assert(object(combat(),"brakk").find("\"breach\":true")!=std::string::npos&&number(hero(),"hp")==88);
  for(int n=0;n<10&&number(enemy(),"hp");++n)hit();
  assert(field(combat(),"phase")=="won");
  assert(call(HTTP_POST,"/api/combat/action",action("stop"),keys[0]).status==200);refresh();
  auto resume=Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"progression","1"}};
  assert(call(HTTP_POST,"/api/brakk/start",resume,keys[0]).status==200);refresh();
  assert(number(growth(),"xp")==24&&number(growth(),"points")==2&&number(growth(),"level")==2);
  assert(number(hero(),"damage")==20&&object(combat(),"brakk").find("\"breach\":false")!=std::string::npos);
  ownTurn();
  auto fresh=action("new-test");
  assert(call(HTTP_POST,"/api/brakk/new-test",fresh,keys[0],false).status==403);refresh();assert(number(growth(),"xp")==24);
  auto wrongBoot=fresh;wrongBoot["boot"]="obsolete";assert(call(HTTP_POST,"/api/brakk/new-test",wrongBoot,keys[0]).status==409);refresh();assert(number(growth(),"xp")==24);
  assert(call(HTTP_POST,"/api/brakk/new-test",fresh,keys[1]).status!=200);refresh();assert(number(growth(),"xp")==24);
  tiles[18].fresh=false;assert(call(HTTP_POST,"/api/brakk/new-test",action("new-test"),keys[0]).status==409);refresh();
  assert(number(growth(),"xp")==24);tiles[18].fresh=true;refresh();
  fresh=action("new-test");assert(call(HTTP_POST,"/api/brakk/new-test",fresh,keys[0]).status==200);refresh();save(".fresh");
  assert(number(growth(),"xp")==0&&number(growth(),"level")==1&&number(growth(),"points")==0&&number(hero(),"hp")==80);
  assert(call(HTTP_POST,"/api/brakk/new-test",fresh,keys[0]).status==409);refresh();
  std::cout<<"Brakk XP HTTP: three real AI minions, once-only completed-wave XP, level2/unspent point, certain respawns, full rest HP, defeat/restart retention and explicit fresh reset passed\n";
}
