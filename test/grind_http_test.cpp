#include "brakk_flow_fixture.h"
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 put(18,1,0);put(11,10,3);refresh();
 assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation","0"},{"progression","1"}},keys[0]).status==200);refresh();save(".playing");
 for(int wave=1;wave<=6;++wave){
  for(int killed=1;killed<=3;++killed){
   for(int n=0;n<12&&number(enemy(),"hp");++n)hit();
   assert(number(enemy(),"hp")==0);refresh();
   assert(number(growth(),"level")==uint32_t(wave+(killed==3)));
   const int corpse=number(enemy(),"tile")-1;
   assert(number(object(combat(),"inventory"),"gold")==uint32_t((wave-1)*3+killed-1));
   assert(sequence().find("\"corpsePending\":true")!=std::string::npos);
   put(-1,10,0);testClock()+=1000;refresh();
   const auto& ring=rpg::lastOverlay.tiles[corpse];if(!(ring.active&&!ring.individual&&ring.green>ring.red&&ring.green>ring.blue)){save(".ring-failure");std::cerr<<"ring at wave "<<wave<<" kill "<<killed<<" tile "<<corpse<<" active="<<ring.active<<" individual="<<ring.individual<<" rgb="<<int(ring.red)<<","<<int(ring.green)<<","<<int(ring.blue)<<"\n";}assert(ring.active&&!ring.individual&&ring.green>ring.red&&ring.green>ring.blue);
   // Out-of-combat movement must collect the actual corpse once, without an AP action.
   const int old=number(hero(),"tile")-1,facing=number(hero(),"facing");
   put(corpse,1,facing);tiles[corpse].fresh=false;refresh();
   assert(number(object(combat(),"inventory"),"gold")==uint32_t((wave-1)*3+killed-1));
   tiles[corpse].fresh=true;refresh();
   assert(number(object(combat(),"inventory"),"gold")==uint32_t((wave-1)*3+killed));
   for(int n=0;n<3;++n)refresh();
   assert(number(object(combat(),"inventory"),"gold")==uint32_t((wave-1)*3+killed));
   assert(number(hero(),"tile")==uint32_t(corpse+1));
   if(wave==1&&killed==1)save(".looted");
   put(old,1,facing);refresh();
   if(killed==3)break;
   const auto next=sequence();assert(field(next,"stage")=="place");
   put(number(next,"tile")-1,10,number(next,"facing"));refresh();
   assert(field(sequence(),"stage")=="fighting");
  }
  assert(field(sequence(),"stage")=="rest");
  assert(number(hero(),"hp")==number(hero(),"maxHp"));
  if(wave==1){assert(number(growth(),"points")==2);auto root=action("talent-learn");root["talent"]="7";assert(call(HTTP_POST,"/api/combat/action",root,keys[0]).status==200);refresh();}
  assert(number(growth(),"points")==1);
  const auto hp=number(hero(),"hp"),xp=number(growth(),"xp");
  for(int n=0;n<10;++n){testClock()+=1000;refresh();assert(number(hero(),"hp")==hp&&number(growth(),"xp")==xp);}
  const char* talent=wave==1?"1":wave==2?"5":wave==3?"2":wave==4?"3":wave==5?"4":"6";
  auto learn=action("talent-learn");learn["talent"]=talent;
  assert(call(HTTP_POST,"/api/combat/action",learn,keys[0]).status==200);refresh();
  assert(number(growth(),"points")==0);
  if(wave==1)save(".rest");
  auto next=action("next-wave");
  assert(call(HTTP_POST,"/api/combat/action",next,keys[1]).status!=200);
  auto bad=next;bad["boot"]="obsolete";assert(call(HTTP_POST,"/api/combat/action",bad,keys[0]).status==409);
  if(wave==6)break;
  assert(call(HTTP_POST,"/api/combat/action",next,keys[0]).status==200);refresh();
  assert(call(HTTP_POST,"/api/combat/action",next,keys[0]).status==409);
  const auto spawn=sequence();assert(field(spawn,"stage")=="place");
  put(number(spawn,"tile")-1,10,number(spawn,"facing"));refresh();
 }
 assert(number(growth(),"level")==7&&number(object(combat(),"talents"),"spent")==7);
 assert(number(object(combat(),"inventory"),"gold")==18);save(".all-talents");
 assert(call(HTTP_POST,"/api/combat/action",action("finish-run"),keys[0]).status==200);refresh();
 assert(field(sequence(),"stage")=="complete"&&number(object(combat(),"inventory"),"gold")==18);save(".complete");
 std::cout<<"Grind HTTP: six waves, manual rest, 6 earned talents, full HP, certain physical loot, once-only18 gold, stale/owner guards and final summary passed\n";
}
