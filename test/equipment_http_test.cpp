#include "brakk_flow_fixture.h"
namespace {
std::string equipment(){return object(combat(),"equipment");}
std::string inventory(){return object(combat(),"inventory");}
Args itemAction(const char* name,int slot){auto a=action(name);a["slot"]=std::to_string(slot);return a;}
Args moveAction(int from,bool fromBag,int to,bool toBag){auto a=action("item-move");a["from"]=std::to_string(from);a["fromBag"]=fromBag?"1":"0";a["to"]=std::to_string(to);a["toBag"]=toBag?"1":"0";return a;}
void change(const char* name,int slot){assert(call(HTTP_POST,"/api/combat/action",itemAction(name,slot),keys[0]).status==200);refresh();}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 put(18,1,0);put(11,10,3);refresh();
 assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation","0"},{"progression","1"}},keys[0]).status==200);refresh();
 assert(number(equipment(),"weaponDamage")==20&&number(equipment(),"armor")==10&&number(enemy(),"damage")==15);
 assert(inventory().find("\"slots\":[23,24,null,null,null,null,null,null,null,null]")!=std::string::npos);save(".playing");
 const auto original=equipment();
 assert(call(HTTP_POST,"/api/combat/action",itemAction("item-unequip",2),keys[0]).status==409);refresh();assert(equipment()==original);
 assert(call(HTTP_POST,"/api/combat/action",moveAction(2,false,8,true),keys[0]).status==409);refresh();assert(equipment()==original);
 for(int killed=1;killed<=3;++killed){
  for(int n=0;n<12&&number(enemy(),"hp");++n){hit();}
  assert(!number(enemy(),"hp"));refresh();
  const int corpse=number(enemy(),"tile")-1;put(-1,10,0);testClock()+=1000;refresh();
  put(corpse,1,number(hero(),"facing"));refresh();
  assert(number(inventory(),"gold")==uint32_t(killed));
  if(killed<3){const auto spawn=sequence();assert(field(spawn,"stage")=="place");put(number(spawn,"tile")-1,10,number(spawn,"facing"));refresh();}
 }
 assert(field(sequence(),"stage")=="rest"&&number(growth(),"level")==2&&number(growth(),"points")==1);
 assert(equipment().find("\"canChange\":true")!=std::string::npos);
 // Isolate the older gear-swap scenarios after checking the new kit separately in weapons_http.
 const auto bagBefore=inventory();auto cursor=bagBefore.find("\"slots\":[")+9;
 for(int slot=0;slot<10;++slot){const auto end=bagBefore.find_first_of(",]",cursor);const auto value=bagBefore.substr(cursor,end-cursor);cursor=end+1;
  if(value!="null"){auto discard=itemAction("item-discard",slot);discard["item"]=value;assert(call(HTTP_POST,"/api/combat/action",discard,keys[0]).status==200);refresh();}
 }
 const auto moveSequence=number(equipment(),"sequence");save(".rest");
 const auto beforeMove=equipment(),beforeInventory=inventory(),beforeGrowth=growth(),beforeSkills=object(combat(),"skills");
 const auto moveHp=number(hero(),"hp"),moveAp=number(combat(),"ap"),moveWard=number(hero(),"ward"),moveRevision=number(combat(),"revision");
 auto drag=moveAction(2,false,8,true);auto malformed=drag;malformed["fromBag"]="2";
 assert(call(HTTP_POST,"/api/combat/action",malformed,keys[0]).status==400);
 malformed=drag;malformed["to"]="10";assert(call(HTTP_POST,"/api/combat/action",malformed,keys[0]).status==400);
 malformed=drag;malformed.erase("toBag");assert(call(HTTP_POST,"/api/combat/action",malformed,keys[0]).status==400);
 malformed=drag;malformed["generation"]="0";assert(call(HTTP_POST,"/api/combat/action",malformed,keys[0]).status==409);
 malformed=drag;malformed["boot"]="obsolete";assert(call(HTTP_POST,"/api/combat/action",malformed,keys[0]).status==409);
 assert(call(HTTP_POST,"/api/combat/action",drag,keys[1]).status!=200);
 refresh();assert(equipment()==beforeMove&&inventory()==beforeInventory);
 assert(call(HTTP_POST,"/api/combat/action",drag,keys[0]).status==200);refresh();save(".moved");
 assert(number(equipment(),"armor")==5&&number(equipment(),"ward")==moveWard&&number(equipment(),"sequence")==moveSequence+1&&number(combat(),"revision")==moveRevision+1);
 assert(inventory().find("\"slots\":[null,null,null,null,null,null,null,null,2,null]")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",drag,keys[0]).status==409);refresh();
 auto noChange=equipment();auto noBagChange=inventory();
 assert(call(HTTP_POST,"/api/combat/action",moveAction(8,true,7,false),keys[0]).status==400);refresh();assert(equipment()==noChange&&inventory()==noBagChange);
 assert(call(HTTP_POST,"/api/combat/action",moveAction(8,true,3,true),keys[0]).status==200);refresh();save(".reordered");
 assert(inventory().find("\"slots\":[null,null,null,2,null,null,null,null,null,null]")!=std::string::npos);
 assert(call(HTTP_POST,"/api/combat/action",moveAction(3,true,2,false),keys[0]).status==200);refresh();save(".returned");
 assert(number(equipment(),"armor")==10&&number(equipment(),"sequence")==moveSequence+3);
 assert(number(hero(),"hp")==moveHp&&number(combat(),"ap")==moveAp&&number(hero(),"ward")==moveWard&&growth()==beforeGrowth&&object(combat(),"skills")==beforeSkills&&inventory()==beforeInventory);
 const auto baseSequence=number(equipment(),"sequence");
 auto request=itemAction("item-unequip",2);auto bad=request;bad["boot"]="obsolete";
 assert(call(HTTP_POST,"/api/combat/action",bad,keys[0]).status==409);
 assert(call(HTTP_POST,"/api/combat/action",request,keys[1]).status!=200);
 const auto hp=number(hero(),"hp"),xp=number(growth(),"xp"),gold=number(inventory(),"gold");
 assert(call(HTTP_POST,"/api/combat/action",request,keys[0]).status==200);refresh();
 assert(number(equipment(),"armor")==5&&number(equipment(),"sequence")==baseSequence+1&&inventory().find("\"slots\":[2,null")!=std::string::npos);save(".unequipped");
 assert(call(HTTP_POST,"/api/combat/action",request,keys[0]).status==409);refresh();
 assert(call(HTTP_POST,"/api/combat/action",itemAction("item-unequip",2),keys[0]).status==409);refresh();
 assert(number(hero(),"hp")==hp&&number(growth(),"xp")==xp&&number(growth(),"points")==1&&number(inventory(),"gold")==gold);
 change("item-equip",0);assert(number(equipment(),"armor")==10&&number(equipment(),"sequence")==baseSequence+2);save(".reequipped");
 change("item-unequip",2);change("item-unequip",6);change("item-unequip",7);
 assert(number(equipment(),"armor")==0&&number(hero(),"damage")==20);save(".naked");
 change("item-unequip",12);assert(number(equipment(),"weaponDamage")==0&&number(hero(),"damage")==0);save(".unarmed");
 // Discard only the captured bag item, with the regular owner/boot/generation/revision guards.
 auto drop=itemAction("item-discard",0);drop["item"]="2";const auto beforeDiscard=inventory(),beforeDiscardGear=equipment();
 auto wrong=drop;wrong["item"]="22";assert(call(HTTP_POST,"/api/combat/action",wrong,keys[0]).status==400);
 wrong=drop;wrong["boot"]="obsolete";assert(call(HTTP_POST,"/api/combat/action",wrong,keys[0]).status==409);
 wrong=drop;wrong["generation"]="0";assert(call(HTTP_POST,"/api/combat/action",wrong,keys[0]).status==409);
 wrong=drop;wrong["slot"]="10";assert(call(HTTP_POST,"/api/combat/action",wrong,keys[0]).status==400);
 assert(call(HTTP_POST,"/api/combat/action",drop,keys[1]).status!=200);refresh();assert(inventory()==beforeDiscard&&equipment()==beforeDiscardGear);
 assert(call(HTTP_POST,"/api/combat/action",drop,keys[0]).status==200);refresh();save(".discarded");
 assert(number(inventory(),"gold")==gold&&number(hero(),"hp")==hp&&number(equipment(),"weaponDamage")==0&&number(equipment(),"armor")==0&&number(equipment(),"ward")==0);
 assert(call(HTTP_POST,"/api/combat/action",drop,keys[0]).status==409);refresh();
 put(18,1,0);put(11,10,3);refresh();
 assert(call(HTTP_POST,"/api/brakk/restart",action("restart"),keys[0]).status==200);refresh();
 assert(number(equipment(),"armor")==0&&number(equipment(),"weaponDamage")==0&&number(hero(),"armor")==0&&number(hero(),"damage")==0&&number(inventory(),"gold")==0&&number(growth(),"xp")==24);save(".restart");
 ownTurn();const auto ap=number(combat(),"ap");auto strike=action("skill-preview");strike["skill"]="1";
 assert(call(HTTP_POST,"/api/combat/action",strike,keys[0]).status==409);refresh();
 assert(number(combat(),"ap")==ap&&object(combat(),"skills").find("no-weapon")!=std::string::npos);
 auto invalid=itemAction("item-unequip",14);assert(call(HTTP_POST,"/api/combat/action",invalid,keys[0]).status==400);
 assert(call(HTTP_POST,"/api/brakk/new-test",action("new-test"),keys[0]).status==200);refresh();
 assert(number(equipment(),"armor")==10&&number(hero(),"armor")==10&&number(hero(),"damage")==20&&number(equipment(),"weaponDamage")==20&&number(equipment(),"sequence")==4&&!number(growth(),"xp"));save(".reset");
 std::cout<<"Equipment HTTP: actual start values, combat refusal, owner/boot/revision guards, physical wave/gold, equip/unequip totals, zero weapon, restart retention and explicit new-test reset passed\n";
}
