#include "dungeon_run.h"
#include <algorithm>
namespace rpg {
namespace {
const uint8_t workerPatterns[3]={10,6,7},guardianPatterns[5]={5,8,9,11,12},heroPatterns[4]={1,3,2,4};
const char* heroNames[4]={"Brakk","Veyra","Nim","Orren"};
const MobDefinition& profile(bool guardian,uint8_t index){
 static const MobDefinition workers[]={
 {"hive-worker","Worker 1","W",CombatAi::Worker,{CombatStats(20,5),CombatStats(20,5),CombatStats(20,5),CombatStats(20,5)},nullptr},
 {"hive-worker","Worker 2","W",CombatAi::Worker,{CombatStats(20,5),CombatStats(20,5),CombatStats(20,5),CombatStats(20,5)},nullptr},
 {"hive-worker","Worker 3","W",CombatAi::Worker,{CombatStats(20,5),CombatStats(20,5),CombatStats(20,5),CombatStats(20,5)},nullptr}};
 static const MobDefinition guardians[]={
 {"hive-guardian","Guardian 1","G",CombatAi::Guardian,{CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25)},nullptr},
 {"hive-guardian","Guardian 2","G",CombatAi::Guardian,{CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25)},nullptr},
 {"hive-guardian","Guardian 3","G",CombatAi::Guardian,{CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25)},nullptr},
 {"hive-guardian","Guardian 4","G",CombatAi::Guardian,{CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25)},nullptr},
 {"hive-guardian","Guardian 5","G",CombatAi::Guardian,{CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25),CombatStats(60,15,0,25)},nullptr}};
 return guardian?guardians[index<5?index:0]:workers[index<3?index:0];
}
int workerRoute(uint8_t room,uint8_t total,uint8_t index){return room?index:total==1?1:total==2?(index?2:0):index;}
bool completeFrame(const TileObservation* board){if(!board)return false;for(int t=0;t<TILE_COUNT;++t)if(!usableTile(board[t]))return false;return true;}
bool emptyFrame(const TileObservation* board){if(!completeFrame(board))return false;for(int t=0;t<TILE_COUNT;++t)if(board[t].match.kind!=MatchKind::Empty)return false;return true;}
}
void DungeonRun::reset(){
 stage_=DungeonStage::Inactive;room_=heroes_=enemies_=workers_=guards_=queued_=setup_=0;seed_=lootRandom_=1;cleanup_=false;rippleUntil_=workRound_=0;recorded_=0;errors_=0;certain_=cartClaimed_=false;fresh_=true;
 placement_=DungeonPlacement();inventory_=DungeonInventory();ground_.clear();carry_=DungeonPartyCarry();workerPending_=nextRoute_=0;
 for(auto& d:drops_)d=0;
 for(auto& p:routePositions_)p=0;
 for(auto& p:cleanupSteps_)p=0;
 pendingCleanup_=false;
}
void DungeonRun::prepareRoom(){
 const auto count=dungeonPopulation(room_,heroes_);workers_=count.workers;guards_=count.guardians;enemies_=workers_+guards_;setup_=queued_=workerPending_=nextRoute_=0;recorded_=0;errors_=0;placement_=DungeonPlacement();ground_.clear();
 for(auto& d:drops_)d=0;
 for(auto& p:routePositions_)p=0;
 for(auto& p:cleanupSteps_)p=0;
 pendingCleanup_=false;
}
void DungeonRun::begin(uint8_t heroes,uint32_t seed){reset();heroes_=heroes;seed_=seed?seed:1;cleanup_=seed_%100<5;lootRandom_=seed_^0x6d2b79f5u;stage_=DungeonStage::Clear;prepareRoom();}
uint8_t DungeonRun::enemyPattern(uint8_t index) const {return index>=enemies_?0:index<workers_?workerPatterns[index]:guardianPatterns[index-workers_];}
const MobDefinition* DungeonRun::enemyProfile(uint8_t index) const{return index>=enemies_?nullptr:&profile(index>=workers_,index<workers_?index:index-workers_);}
void DungeonRun::updatePlacement(CombatEngine& engine,const GameSession& game,const TileObservation* board,uint32_t now){
 const auto& room=definition();errors_=0;
 // Unknown or extra pieces cannot silently become part of the room setup.
 for(int t=0;t<TILE_COUNT;++t)if(knownPiece(board[t])){bool allowed=false;for(uint8_t h=1;h<=heroes_;++h)allowed=allowed||game.hero(h)->pattern==board[t].match.patternId;for(uint8_t n=0;n<enemies_;++n)allowed=allowed||enemyPattern(n)==board[t].match.patternId;int copies=0;for(int other=0;other<TILE_COUNT;++other)if(knownPiece(board[other])&&board[other].match.patternId==board[t].match.patternId)++copies;if(!allowed||copies>1)errors_|=uint64_t(1)<<t;}
 if(errors_)return;
 CombatUnit seeds[COMBAT_MAX_UNITS];
 for(uint8_t index=0;index<heroes_+enemies_;++index){
  const bool hero=index<heroes_;const uint8_t enemy=index-heroes_;DungeonPlacement wanted;wanted.actor=index+1;wanted.hero=hero;
  if(hero){const auto& h=*game.hero(index+1);wanted.pattern=h.pattern?h.pattern:heroPatterns[h.characterId-1];wanted.tile=room.heroes[index];wanted.name=heroNames[h.characterId-1];}
  else{wanted.pattern=enemyPattern(enemy);wanted.name=enemyProfile(enemy)->name;wanted.tile=enemy<workers_?room.workers[workerRoute(room_,workers_,enemy)]:room.guardians[enemy-workers_];wanted.facing=enemy<workers_?room.routes[workerRoute(room_,workers_,enemy)].facing[0]:3;}
  const bool down=hero&&carry_.valid&&!carry_.heroes[index].hp;const auto seen=locatePiece(board,wanted.pattern);
  if(!down&&(seen.presence!=PiecePresence::Present||seen.tile!=wanted.tile||(wanted.facing>=0&&seen.facing!=wanted.facing))){placement_=wanted;return;}
  auto& u=seeds[index];u.id=index+1;u.pattern=wanted.pattern;u.tile=wanted.tile;u.facing=down?0:seen.facing;
  if(hero){const auto& h=*game.hero(index+1);u.controller=h.controller;u.characterId=h.characterId;u.stats=brakkHeroStats(BrakkProfile(fresh_?1:engine.characterProgress(h.characterId).level));u.removed=down;u.hp=down?0:u.stats.maxHp;}
  else{u.team=CombatTeam::Enemy;u.ai=enemyProfile(enemy)->ai;u.stats=mobStats(*enemyProfile(enemy),heroes_);u.experience=brakkMinionExperience();}
 }
 const auto result=engine.startDungeonRoom(dungeonGeometry(room),seeds,heroes_+enemies_,seed_,board,now,carry_.valid?&carry_:nullptr,fresh_);
 if(result==CombatError::Ok){fresh_=false;placement_=DungeonPlacement();stage_=DungeonStage::Explore;}
}
void DungeonRun::updateWork(CombatEngine& engine){
 const auto& s=engine.view();if(s.phase!=CombatPhase::Playing||!s.active||s.block!=CombatBlock::None||s.skills.motion.actor||s.skills.run.phase!=SkillPhase::None)return;
 const auto& u=s.units[s.active-1];if(u.ai!=CombatAi::Worker)return;
 const uint8_t index=u.id-heroes_-1;if(index>=workers_)return;
 const auto& route=definition().routes[workerRoute(room_,workers_,index)];
 if(workerPending_==u.id){if(s.pending.active())return;if(pendingCleanup_)++cleanupSteps_[index];else routePositions_[index]=nextRoute_;pendingCleanup_=false;workerPending_=0;engine.completeEnemyActivation();return;}
 if(s.pending.active())return;
 if(cleanup_&&!room_&&cleanupSteps_[index]<7){
  static const uint8_t paths[3][3]={{5,4,8},{6,5,9},{7,6,5}};
  const int routeIndex=workerRoute(0,workers_,index);const auto step=cleanupSteps_[index];
  const int goal=step==0||step==5?1:step==6?0:2;
  const int destination=definition().tile(paths[routeIndex][goal]);
  const int facing=step>=2&&step<=4?(routeIndex==0?4:combatDirection(engine.geometry(),destination,definition().tile(routeIndex==1?13:4))):destination==u.tile?route.facing[0]:combatDirection(engine.geometry(),u.tile,destination);
  if(destination==u.tile&&facing==u.facing){++cleanupSteps_[index];engine.completeEnemyActivation();return;}
  const auto result=engine.requestWorkerStep(u.id,destination,facing);
  if(result==CombatError::Ok){workerPending_=u.id;pendingCleanup_=true;}else if(result==CombatError::NotReady)engine.completeEnemyActivation();return;
 }
 const auto pos=routePositions_[index];const bool work=s.round%2==1;
 const auto next=work?pos:uint8_t((pos+1)%route.count);const int destination=definition().tile(route.labels[next]);
 const int facing=work?route.facing[pos]:combatDirection(engine.geometry(),u.tile,destination);
 if(destination==u.tile&&facing==u.facing){engine.completeEnemyActivation();return;}
 const auto result=engine.requestWorkerStep(u.id,destination,facing);
 if(result==CombatError::Ok){workerPending_=u.id;nextRoute_=next;}else if(result==CombatError::NotReady)engine.completeEnemyActivation();
}
void DungeonRun::updateArrival(CombatEngine& engine,const TileObservation* board,uint32_t now){
 if(!queued_){if(placement_.arrival)placement_=DungeonPlacement();return;}
 const auto& s=engine.view();const int entry=definition().exit;
 for(const auto& u:s.units)if(u.id&&u.hp&&u.tile==entry){engine.pauseDungeon(false);return;}
 if(!placement_.arrival&&(s.block!=CombatBlock::None||s.pending.active()||s.skills.run.phase!=SkillPhase::None||s.skills.motion.actor||s.skills.intent.step!=BossStep::None||s.skills.talents.shockActor||s.skills.talents.pushes))return;
 if(!placement_.arrival){if(board[entry].match.kind!=MatchKind::Empty)return;placement_=DungeonPlacement();placement_.arrival=true;placement_.actor=heroes_+enemies_+1;placement_.pattern=guardianPatterns[guards_];placement_.tile=entry;placement_.facing=3;placement_.name=profile(true,guards_).name;}
 engine.pauseDungeon(true);const auto seen=locatePiece(board,placement_.pattern);
 if(seen.presence!=PiecePresence::Present||seen.tile!=entry||seen.facing!=3)return;
 CombatUnit guardian;guardian.id=placement_.actor;guardian.pattern=placement_.pattern;guardian.tile=entry;guardian.facing=3;guardian.team=CombatTeam::Enemy;guardian.ai=CombatAi::Guardian;guardian.stats=profile(true,guards_).partyStats[heroes_-1];guardian.experience=brakkMinionExperience();
 if(engine.spawnDungeonEnemy(guardian,board,now)!=CombatError::Ok)return;
 ++guards_;++enemies_;--queued_;placement_=DungeonPlacement();engine.setDungeonIncoming(queued_);engine.pauseDungeon(false);
}
void DungeonRun::loot(CombatEngine& engine){
 const auto& s=engine.view();for(const auto& u:s.units)if(u.id&&u.team==CombatTeam::Enemy&&!u.hp&&!(recorded_&(uint16_t(1)<<(u.id-1)))){
  recorded_|=uint16_t(1)<<(u.id-1);if(u.tile>=0&&u.tile<TILE_COUNT){if(drops_[u.tile]<UINT16_MAX)++drops_[u.tile];const auto item=rollRaiderItem(lootRandom_);if(item)ground_.add(u.tile,item);}
 }
 if(s.block!=CombatBlock::None||s.pending.active()||engine.dungeonCombat().paused||s.skills.run.phase!=SkillPhase::None||s.skills.motion.actor)return;
 for(const auto& u:s.units)if(u.id&&u.hp&&u.team==CombatTeam::Party){
  const auto seen=engine.pieceSighting(u.id);if(seen.presence!=PiecePresence::Present||seen.tile!=u.tile||seen.facing!=u.facing)continue;
  if(drops_[u.tile]){const auto amount=drops_[u.tile];inventory_.gold=uint32_t(std::min<uint64_t>(UINT32_MAX,uint64_t(inventory_.gold)+amount));drops_[u.tile]=0;if(!++inventory_.sequence)++inventory_.sequence;}
  const auto received=engine.collectItems(u.id,ground_,u.tile);if(received.count){inventory_.lastItem=received.lastItem;inventory_.lastCount=received.count;if(!++inventory_.itemSequence)++inventory_.itemSequence;}
 }
}
void DungeonRun::update(CombatEngine& engine,const GameSession& game,const TileObservation* board,uint32_t now){
 now_=now;
 if(!active()||stage_==DungeonStage::Complete||stage_==DungeonStage::Defeat)return;
 certain_=completeFrame(board);
 if(stage_==DungeonStage::Clear){if(emptyFrame(board)){stage_=DungeonStage::Place;placement_=DungeonPlacement();updatePlacement(engine,game,board,now);}return;}
 if(stage_==DungeonStage::Place){if(certain_)updatePlacement(engine,game,board,now);return;}
 engine.pauseDungeon(!certain_||placement_.arrival,!certain_);engine.observe(board,now);
 if(engine.view().phase==CombatPhase::Lost){stage_=DungeonStage::Defeat;placement_=DungeonPlacement();return;}
 if(!certain_)return;
 const bool was=stage_==DungeonStage::Explore;uint16_t calls=engine.takeDungeonCalls();while(calls){++queued_;calls&=calls-1;}engine.setDungeonIncoming(queued_);
 const auto& s=engine.view();
 if(engine.dungeonCombat().exploring&&s.block==CombatBlock::None&&!s.pending.active()&&!s.skills.motion.actor&&s.skills.run.phase==SkillPhase::None){
  uint8_t discovered=0;for(const auto& enemy:s.units)if(enemy.id&&enemy.hp&&enemy.team==CombatTeam::Enemy)for(const auto& hero:s.units)if(hero.id&&hero.hp&&hero.team==CombatTeam::Party&&dungeonVisible(definition(),enemy.tile,enemy.facing,hero.tile)){discovered=hero.id;break;}
  if(discovered)engine.beginDungeonCombat(discovered,false);
 }
 if(was&&!engine.dungeonCombat().exploring){rippleUntil_=now+900;workerPending_=0;}
 stage_=engine.dungeonCombat().exploring?DungeonStage::Explore:DungeonStage::Combat;
 loot(engine);updateArrival(engine,board,now);if(engine.dungeonCombat().exploring&&!placement_.active())updateWork(engine);
}
bool DungeonRun::canLeave(const CombatEngine& engine) const {
 const auto& s=engine.view();if(!active()||!certain_||!engine.dungeonCombat().exploring||engine.dungeonCombat().paused||queued_||placement_.active()||s.phase!=CombatPhase::Playing||s.block!=CombatBlock::None||s.pending.active()||s.skills.run.phase!=SkillPhase::None||s.skills.motion.actor||s.skills.talents.shockActor||s.skills.talents.pushes)return false;
 bool any=false;for(const auto& u:s.units)if(u.id&&u.hp&&u.team==CombatTeam::Party){any=true;const auto seen=engine.pieceSighting(u.id);if(!(definition().gather&(uint64_t(1)<<u.tile))||seen.presence!=PiecePresence::Present||seen.tile!=u.tile||seen.facing!=u.facing)return false;}
 return any;
}
CombatError DungeonRun::nextRoom(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision){
 const auto& s=engine.view();if(revision!=s.revision)return CombatError::Stale;if(actor<1||actor>4||!s.units[actor-1].id||s.units[actor-1].controller!=controller)return CombatError::NotOwner;
 if(!canLeave(engine))return CombatError::Blocked;
 if(room_==1){engine.finishDungeon();stage_=DungeonStage::Complete;return CombatError::Ok;}
 carry_=engine.captureDungeonParty();engine.stop();++room_;stage_=DungeonStage::Clear;prepareRoom();return CombatError::Ok;
}
bool DungeonRun::canInvestigate(const CombatEngine& engine,uint8_t actor) const {
 const auto& s=engine.view();if(room_||cartClaimed_||!certain_||stage_!=DungeonStage::Explore||!engine.dungeonCombat().exploring||engine.dungeonCombat().paused||actor<1||actor>4||actor!=s.active||!s.units[actor-1].hp||s.block!=CombatBlock::None||s.pending.active()||s.skills.run.phase!=SkillPhase::None||s.skills.motion.actor)return false;
 const auto& u=s.units[actor-1];const auto seen=engine.pieceSighting(actor);if(seen.presence!=PiecePresence::Present||seen.tile!=u.tile||seen.facing!=u.facing)return false;
 return combatDistance(engine.geometry(),u.tile,definition().tile(10))==1||combatDistance(engine.geometry(),u.tile,definition().tile(11))==1;
}
CombatError DungeonRun::investigate(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision){
 const auto& s=engine.view();if(revision!=s.revision)return CombatError::Stale;if(actor<1||actor>4||s.units[actor-1].controller!=controller)return CombatError::NotOwner;if(!canInvestigate(engine,actor))return CombatError::Blocked;
 for(const auto& u:s.units)if(u.id&&u.hp&&u.ai==CombatAi::Worker){engine.beginDungeonCombat(actor,false);stage_=DungeonStage::Combat;rippleUntil_=engine.now()+900;return CombatError::Ok;}
 const auto result=engine.claimDungeonItem(actor,23);if(result==CombatError::Ok){cartClaimed_=true;inventory_.lastItem=23;inventory_.lastCount=1;if(!++inventory_.itemSequence)++inventory_.itemSequence;}return result;
}
}
