#include "combat_trial.h"
#include "bord.h"
#include <cstdio>
namespace rpg {
const RoomDefinition& sandboxVisualRoom(){
 struct View {RoomCell cells[TILE_COUNT];RoomDefinition room;View(){for(int n=0;n<TILE_COUNT;++n)cells[n]={int8_t(bordX[n]),int8_t(bordY[n])};room={"sandbox-01","Sandbox",cells,TILE_COUNT,nullptr,0};}};
 static const View view;return view.room;
}
CombatError CombatTrial::startSandbox(GameSession& game,uint8_t controller,uint32_t generation,const SandboxConfig& config,const uint8_t* owners,uint32_t seed){
 if(!controller||!game.occupied(controller)||(game.host()?controller!=game.host():controller!=1))return CombatError::NotHost;
 if(generation!=game.generation())return CombatError::Stale;
 if(config.heroes<1||config.heroes>4||!config.count||config.count>SANDBOX_MAX_DUMMIES||config.heroes+config.count>COMBAT_MAX_UNITS||!owners)return CombatError::Invalid;
 for(uint8_t n=0;n<config.count;++n)if(!monsterDefinition(config.monsters[n])||!sandboxMonster(*monsterDefinition(config.monsters[n])))return CombatError::Invalid;
 uint8_t characters[]={1,2,3,4};GameSession next=game;
 if(next.createFixedParty(controller,generation,config.heroes,characters,owners)!=SessionError::Ok)return CombatError::Invalid;
 configureEncounter(EncounterDefinition(nullptr,0,CombatRuleset::Dungeon));
 game=next;generation_=game.generation();heroes_=config.heroes;lootRandom_=seed?seed:1;sandbox_.active=true;sandbox_.count=config.count;
 for(uint8_t n=0;n<config.count;++n){sandbox_.monsters[n]=config.monsters[n];sandbox_.profiles[n]=*monsterDefinition(config.monsters[n]);sandbox_.enabled[n]=config.enabled[n]&&!trainingDummy(sandbox_.profiles[n]);
  std::snprintf(sandbox_.names[n],sizeof(sandbox_.names[n]),"%s %u",sandbox_.profiles[n].name,unsigned(n+1));sandbox_.profiles[n].name=sandbox_.names[n];sandbox_.pointers[n]=&sandbox_.profiles[n];}
 encounter_=EncounterDefinition(sandbox_.pointers,sandbox_.count,CombatRuleset::Dungeon);return CombatError::Ok;
}
void CombatTrial::updateSandbox(const GameSession& game,const TileObservation* board,uint32_t now){
 if(generation_!=game.generation()){sandbox_.clear();engine_.stop();return;}
 sandbox_.certain=board!=nullptr;sandbox_.ambiguous=false;heroes_=game.heroCount();
 if(board)for(int t=0;t<TILE_COUNT;++t)if(!usableTile(board[t]))sandbox_.certain=false;
 if(engine_.view().phase==CombatPhase::Setup&&sandbox_.certain){
  uint16_t used=0;for(uint8_t h=1;h<=heroes_;++h)used|=uint16_t(1)<<game.hero(h)->pattern;
  for(uint8_t n=0;n<sandbox_.bound;++n)used|=uint16_t(1)<<sandbox_.patterns[n];
  uint16_t found=0;uint8_t candidate=0,count=0;
  for(int t=0;t<TILE_COUNT;++t)if(knownPiece(board[t])){const auto p=board[t].match.patternId;
   if(!(used&(uint16_t(1)<<p))&&!(found&(uint16_t(1)<<p))){found|=uint16_t(1)<<p;candidate=p;++count;}}
  sandbox_.ambiguous=count>1;
  if(sandbox_.bound<sandbox_.count&&count==1&&locatePiece(board,candidate).presence==PiecePresence::Present){sandbox_.patterns[sandbox_.bound++]=candidate;}
  if(sandbox_.bound==sandbox_.count){
   CombatUnit seeds[COMBAT_MAX_UNITS];bool ready=!sandbox_.ambiguous;
   uint16_t permitted=used;for(uint8_t n=0;n<sandbox_.count;++n)permitted|=uint16_t(1)<<sandbox_.patterns[n];
   for(int t=0;t<TILE_COUNT;++t)if(knownPiece(board[t])&&!(permitted&(uint16_t(1)<<board[t].match.patternId)))ready=false;
   for(uint8_t h=1;h<=heroes_;++h){const auto& hero=*game.hero(h);const auto seen=locatePiece(board,hero.pattern);if(seen.presence!=PiecePresence::Present){ready=false;continue;}
    auto& u=seeds[h-1];u.id=h;u.characterId=hero.characterId;u.controller=hero.controller;u.pattern=hero.pattern;u.tile=seen.tile;u.facing=seen.facing;u.stats=CombatStats(80,20);}
   uint16_t passive=0,fixed=0;
   for(uint8_t n=0;n<sandbox_.count;++n){const auto seen=locatePiece(board,sandbox_.patterns[n]);if(seen.presence!=PiecePresence::Present){ready=false;continue;}
    auto& u=seeds[heroes_+n];u.id=heroes_+n+1;u.pattern=sandbox_.patterns[n];u.team=CombatTeam::Enemy;u.ai=sandbox_.profiles[n].ai;u.stats=mobStats(sandbox_.profiles[n],heroes_);u.tile=seen.tile;u.facing=seen.facing;if(!sandbox_.enabled[n])passive|=uint16_t(1)<<(u.id-1);if(trainingDummy(sandbox_.profiles[n]))fixed|=uint16_t(1)<<(u.id-1);}
   if(ready){auto map=trialGeometry();map.allowed=(uint64_t(1)<<TILE_COUNT)-1;
    if(engine_.startDungeonRoom(map,seeds,heroes_+sandbox_.count,lootRandom_,board,now,nullptr,true)==CombatError::Ok)engine_.configureSandbox(passive,fixed);}
  }
 }else if(engine_.view().phase!=CombatPhase::Setup){engine_.observe(board,now);engine_.takeDungeonCalls();}
 for(uint8_t n=0;n<COMBAT_MAX_UNITS;++n)sightings_[n]=locatePiece(board,n<sandbox_.count?sandbox_.patterns[n]:0);
}
}
