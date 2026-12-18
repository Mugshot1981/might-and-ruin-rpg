#include "brakk_flow_fixture.h"
namespace {
void dawnAct(const char* name,Args extra={}){auto args=action(name);for(const auto& item:extra)args[item.first]=item.second;const auto response=call(HTTP_POST,"/api/combat/action",args,keys[0]);if(response.status!=200){save(".failure");std::cerr<<name<<": "<<response.body<<"\n";}assert(response.status==200);refresh();}
bool dawnKnown(int talent){const auto data=object(combat(),"talents");const auto begin=data.find("\"learned\":[")+11,end=data.find(']',begin);return (","+data.substr(begin,end-begin)+",").find(","+std::to_string(talent)+",")!=std::string::npos;}
int dawnCooldown(int skill){const auto data=object(combat(),"skills");auto begin=data.find("\"cooldowns\":[")+13;for(int n=1;n<skill;++n)begin=data.find(',',begin)+1;return std::stoi(data.substr(begin));}
void dawnCast(int skill,int target){
 ownTurn();const auto chosen=target==1?hero():enemy();const int tile=number(chosen,"tile")-1,pattern=target==1?1:10,face=number(chosen,"facing");
 dawnAct("skill-preview",{{"skill",std::to_string(skill)}});assert(field(object(combat(),"skills"),"phase")=="aim");put(-1,pattern,0);refresh();put(tile,pattern,face);refresh();assert(field(object(combat(),"skills"),"phase")=="timing");
 if(skill==12){
  for(int ray=1;ray<=3;++ray){const auto starts=number(object(combat(),"skills"),"starts");const auto cues=skillPreparationCalls[12];testClock()=starts;refresh();assert(skillPreparationCalls[12]==cues+1);refresh();assert(skillPreparationCalls[12]==cues+1);save(ray==1?".sun-ready":ray==2?".sun-two":".sun-three");testClock()=starts+1200;refresh();save(".sun-crit");dawnAct("skill-hit",{{"occurred",std::to_string(testClock())},{"run",std::to_string(starts)}});}
  save(".sun-hit");return;
 }
 const auto starts=number(object(combat(),"skills"),"starts");const auto healCues=skillPreparationCalls[13],heartbeats=mendingHeartbeats;
 if(skill==14){const auto cues=skillPreparationCalls[14];testClock()=starts;refresh();assert(skillPreparationCalls[14]==cues+1);refresh();assert(skillPreparationCalls[14]==cues+1);}
 if(skill==13){save(".heal-ready");const auto audio=skillAudioCalls;testClock()=starts+400;refresh();save(".heal-first");assert(skillAudioCalls==audio+1&&mendingHeartbeats==heartbeats+1);refresh();assert(skillAudioCalls==audio+1&&mendingHeartbeats==heartbeats+1);testClock()=starts+1000;refresh();save(".heal-second");assert(skillAudioCalls==audio+2&&mendingHeartbeats==heartbeats+2);}
 static bool earlyHeal=false;const bool early=skill==13&&!earlyHeal;if(early)earlyHeal=true;testClock()=starts+(skill==13?(early?1520:1600):1200);refresh();const auto pixel=rpg::lastOverlay.tiles[skill==12?number(hero(),"tile")-1:tile].leds[0];assert(pixel.green>=245&&pixel.red>=50&&pixel.red<=70);save(skill==12?".sun-crit":skill==13?".heal-crit":".ring-crit");dawnAct("skill-hit",{{"occurred",std::to_string(testClock())},{"run",std::to_string(starts)}});save(skill==12?".sun-hit":skill==13?".heal-hit":".ring-hit");if(skill==13)assert(skillPreparationCalls[13]==healCues+3&&mendingHeartbeats==heartbeats+2);
}
void dawnFightStep(){
 ownTurn();if(number(hero(),"hp")<45&&object(combat(),"inventory").find("\"slots\":[24,")!=std::string::npos&&object(combat(),"equipment").find("\"canDrink\":true")!=std::string::npos)dawnAct("item-use",{{"slot","0"},{"item","24"}});
 if(dawnKnown(9)&&number(hero(),"hp")<60&&!dawnCooldown(13)){dawnCast(13,1);ownTurn();}
 if(dawnKnown(8)){
  const int from=number(hero(),"tile")-1,to=number(enemy(),"tile")-1;const int distance=rpg::skillDistance(rpg::trialGeometry(),from,to),direction=rpg::skillDirection(rpg::trialGeometry(),from,to);
  if(distance<=3){if(int(number(hero(),"facing"))!=direction){put(from,1,direction);refresh();ownTurn();}dawnCast(12,2);if(field(combat(),"phase")=="playing"&&number(combat(),"active")==1)dawnAct("end-turn");return;}
 }
 hit();
}
void prepareDawnweaver(){
 refresh();boot=field(state,"boot");if(field(combat(),"phase")!="setup"){dawnAct("stop");}
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}put(18,1,0);put(11,10,3);refresh();
 Args begin={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"progression","1"}};assert(call(HTTP_POST,"/api/brakk/start",begin,keys[0]).status==200);refresh();
 auto fresh=action("new-test");assert(call(HTTP_POST,"/api/brakk/new-test",fresh,keys[0]).status==200);refresh();assert(number(growth(),"xp")==0&&number(growth(),"points")==0);save(".neutral");
 for(int wave=1;wave<=6;++wave){for(int killed=1;killed<=3;++killed){for(int attempt=0;attempt<24&&number(enemy(),"hp");++attempt){dawnFightStep();if(!dawnKnown(9)&&number(growth(),"points")){save(".first-choice");dawnAct("talent-learn",{{"talent","9"}});save(".first-spell");}}
   assert(!number(enemy(),"hp"));put(-1,10,0);refresh();if(killed<3){const auto next=sequence();assert(field(next,"stage")=="place");put(number(next,"tile")-1,10,number(next,"facing"));refresh();}}
  assert(field(sequence(),"stage")=="rest");const int talent=wave<=3?24:wave==4?8:wave==5?10:15;dawnAct("talent-learn",{{"talent",std::to_string(talent)}});if(wave==5)save(".level6");if(wave==6)break;dawnAct("next-wave");const auto next=sequence();put(number(next,"tile")-1,10,number(next,"facing"));refresh();
 }
 assert(number(growth(),"level")==7&&number(growth(),"points")==0&&number(object(combat(),"talents"),"spent")==7);save(".level7");dawnAct("next-wave");const auto next=sequence();put(number(next,"tile")-1,10,number(next,"facing"));refresh();ownTurn();
 // The earned build remains playable; expose a real target selection and pulse snapshot.
 const int from=number(hero(),"tile")-1,to=number(enemy(),"tile")-1,direction=rpg::skillDirection(rpg::trialGeometry(),from,to);if(int(number(hero(),"facing"))!=direction){put(from,1,direction);refresh();ownTurn();}
 save(".ready");dawnAct("skill-preview",{{"skill","14"}});save(".aim");const auto foe=enemy();put(-1,10,0);refresh();put(number(foe,"tile")-1,10,number(foe,"facing"));refresh();const auto glareCues=skillPreparationCalls[14];testClock()=number(object(combat(),"skills"),"starts");refresh();assert(skillPreparationCalls[14]==glareCues+1);refresh();assert(skillPreparationCalls[14]==glareCues+1);testClock()=number(object(combat(),"skills"),"starts")+1200;refresh();save(".pulse");dawnAct("skill-hit",{{"occurred",std::to_string(testClock())}});save(".dazzled");
 assert(object(combat(),"talents").find("\"dazzled\":30")!=std::string::npos);
}
}
int main(int argc,char** argv){output=argc>1?argv[1]:"";assert(rpg::startPhoneService());prepareDawnweaver();std::cout<<"Dawnweaver HTTP: actual first-hit choice, six real grind waves, paid Heal/three Spell Power ranks/both spells plus Deep Glare, real healing/ranged execution and upgraded physical Dazzle30% passed\n";return 0;}
