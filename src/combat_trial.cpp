#include "combat_trial.h"
namespace rpg {
CombatError CombatTrial::startDungeon(GameSession& game,uint8_t controller,uint32_t generation,uint8_t heroes,const uint8_t* owners,uint32_t seed){
 if(!controller||!game.occupied(controller)||(game.host()?controller!=game.host():controller!=1))return CombatError::NotHost;
 if(generation!=game.generation())return CombatError::Stale;
 if(heroes<1||heroes>4||!owners)return CombatError::Invalid;
 uint8_t characters[4]={1,2,3,4};GameSession next=game;
 if(next.createFixedParty(controller,generation,heroes,characters,owners)!=SessionError::Ok)return CombatError::Invalid;
 configureEncounter(EncounterDefinition(nullptr,0,CombatRuleset::Dungeon));game=next;generation_=game.generation();heroes_=heroes;
 dungeon_.begin(heroes,seed);return CombatError::Ok;
}

void CombatTrial::configureEncounter(EncounterDefinition encounter){
  // Avoid constructing a second full engine on the ESP32 HTTP-task stack.
  dungeon_.reset();sandbox_.clear();engine_.stop();minions_=MinionSequence();ground_.clear();encounter_=encounter;generation_=0;heroes_=binding_=0;
  for(auto& pattern:patterns_)pattern=0;
  for(auto& sight:sightings_)sight=PieceSighting();
}
bool CombatTrial::bossEncounter() const {
  if(!encounter_.mobs||encounter_.count>COMBAT_MAX_UNITS)return false;
  for(uint8_t i=0;i<encounter_.count;++i)if(encounter_.mobs[i]&&encounter_.mobs[i]->ai==CombatAi::SolarArcanist)return true;
  return false;
}
uint8_t CombatTrial::enemyCount() const {
  if(sandbox_.active)return sandbox_.count;
  if(dungeon_.active())return dungeon_.enemyCount();
  if(heroes_<1 || heroes_>4 || !encounter_.mobs || !encounter_.count ||
     encounter_.count>COMBAT_MAX_UNITS-heroes_)return 0;
  for(uint8_t i=0;i<encounter_.count;++i)
    if(!encounter_.mobs[i] || !encounter_.mobs[i]->type || !encounter_.mobs[i]->name || !encounter_.mobs[i]->labelPrefix)return 0;
  return encounter_.count;
}
uint8_t CombatTrial::enemyId(uint8_t index) const {return index<enemyCount() ? heroes_+index+1 : 0;}
int CombatTrial::enemyIndex(uint8_t enemy) const {
  return enemy>heroes_ && enemy<=heroes_+enemyCount() ? int(enemy)-heroes_-1 : -1;
}
uint8_t CombatTrial::enemyPattern(uint8_t enemy) const {
  const int index=enemyIndex(enemy);return index<0 ? 0 : sandbox_.active?sandbox_.patterns[index]:dungeon_.active()?dungeon_.enemyPattern(index):patterns_[index];
}
const MobDefinition* CombatTrial::enemyProfile(uint8_t enemy) const {
  const int index=enemyIndex(enemy);return index<0 ? nullptr : sandbox_.active?&sandbox_.profiles[index]:dungeon_.active()?dungeon_.enemyProfile(index):encounter_.mobs[index];
}
PieceSighting CombatTrial::enemySighting(uint8_t enemy) const {
  const int index=enemyIndex(enemy);return index<0 ? PieceSighting() : sightings_[index];
}
bool CombatTrial::patternUsed(uint8_t pattern,uint8_t exceptEnemy) const {
  if(!pattern)return false;
  for(uint8_t i=0;i<enemyCount();++i)if(enemyId(i)!=exceptEnemy && patterns_[i]==pattern)return true;
  return false;
}
CombatError CombatTrial::authorize(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision) const {
  if(!controller || !game.heroCount() || game.host()!=controller)return CombatError::NotHost;
  if(generation!=game.generation() || generation_!=generation || heroes_!=game.heroCount() ||
     revision!=engine_.view().revision)return CombatError::Stale;
  return CombatError::Ok;
}
void CombatTrial::update(const GameSession& game,const TileObservation* board,uint32_t now) {
  if(sandbox_.active){updateSandbox(game,board,now);return;}
  if(dungeon_.active()){
    if(generation_!=game.generation()){dungeon_.reset();engine_.stop();return;}
    heroes_=game.heroCount();dungeon_.update(engine_,game,board,now);
    for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)sightings_[i]=locatePiece(board,i<enemyCount()?dungeon_.enemyPattern(i):0);
    return;
  }
  if(generation_!=game.generation()) {
    generation_=game.generation();binding_=0;
    for(auto& pattern:patterns_)pattern=0;
    engine_.stop();minions_=MinionSequence();ground_.clear();
  }
  heroes_=game.heroCount();
  for(uint8_t i=0;i<COMBAT_MAX_UNITS;++i)sightings_[i]=locatePiece(board,i<enemyCount() ? patterns_[i] : 0);
  engine_.observe(board,now);
  updateMinions(board,now);
}
CombatError CombatTrial::bindStart(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,uint8_t enemy) {
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(locked())return CombatError::Locked;
  if(enemyIndex(enemy)<0)return CombatError::Invalid;
  if(game.bindingHero() || binding_)return CombatError::BindingBusy;
  binding_=enemy;engine_.stop();return CombatError::Ok;
}
CombatError CombatTrial::bindConfirm(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,
                                    uint8_t enemy,uint8_t tile,uint8_t pattern,const TileObservation* board) {
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(locked())return CombatError::Locked;
  const int index=enemyIndex(enemy);if(index<0)return CombatError::Invalid;
  if(binding_!=enemy || game.bindingHero())return CombatError::BindingBusy;
  if(!board || tile>=TILE_COUNT || !knownPiece(board[tile]) || board[tile].match.patternId!=pattern)return CombatError::NotReady;
  for(uint8_t h=1;h<=game.heroCount();++h)if(game.hero(h)->pattern==pattern)return CombatError::PatternUsed;
  if(game.fixedHeroes() && pattern>=1 && pattern<=4)return CombatError::PatternUsed;
  if(patternUsed(pattern,enemy))return CombatError::PatternUsed;
  const auto sight=locatePiece(board,pattern);
  if(sight.presence!=PiecePresence::Present || sight.tile!=tile)return CombatError::NotReady;
  patterns_[index]=pattern;sightings_[index]=sight;binding_=0;engine_.stop();return CombatError::Ok;
}
CombatError CombatTrial::bindCancel(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,uint8_t enemy) {
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(locked())return CombatError::Locked;
  if(enemyIndex(enemy)<0)return CombatError::Invalid;
  if(binding_!=enemy)return CombatError::BindingBusy;
  binding_=0;engine_.stop();return CombatError::Ok;
}
CombatError CombatTrial::unbind(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,uint8_t enemy) {
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(locked())return CombatError::Locked;
  const int index=enemyIndex(enemy);if(index<0)return CombatError::Invalid;
  if(binding_ && binding_!=enemy)return CombatError::BindingBusy;
  patterns_[index]=0;sightings_[index]=PieceSighting();binding_=0;engine_.stop();return CombatError::Ok;
}
CombatError CombatTrial::start(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision,
                              uint32_t seed,const TileObservation* board,uint32_t now,BrakkProfile profile) {
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(locked())return CombatError::Locked;
  if(brakkEncounter()&&!profile.valid())return CombatError::Invalid;
  if(binding_ || game.bindingHero())return CombatError::BindingBusy;
  if(!enemyCount())return CombatError::NotReady;
  CombatUnit seeds[COMBAT_MAX_UNITS];
  for(uint8_t h=1;h<=game.heroCount();++h) {
    const auto& hero=*game.hero(h);const auto seen=locatePiece(board,hero.pattern);
    if(!hero.controller || !hero.pattern || seen.presence!=PiecePresence::Present)return CombatError::NotReady;
    auto& u=seeds[h-1];u.id=h;u.controller=hero.controller;u.pattern=hero.pattern;u.characterId=hero.characterId;
    u.tile=seen.tile;u.facing=seen.facing;u.stats=brakkEncounter()?brakkHeroStats(profile):bossEncounter()?CombatStats(12,2):trialHeroStats();
  }
  for(uint8_t i=0;i<enemyCount();++i) {
    if(!patterns_[i])return CombatError::NotReady;
    const auto seen=locatePiece(board,patterns_[i]);if(seen.presence!=PiecePresence::Present)return CombatError::NotReady;
    auto& u=seeds[enemyId(i)-1];u.id=enemyId(i);u.pattern=patterns_[i];u.team=CombatTeam::Enemy;
    u.tile=seen.tile;u.facing=seen.facing;u.stats=mobStats(*encounter_.mobs[i],game.heroCount());u.ai=encounter_.mobs[i]->ai;
    if(brakkEncounter())u.stats.maxHp=profile.raiderHp;
    // The test arena rewards one complete wave; isolated kills cannot grant a level.
  }
  const auto result=engine_.start(seeds,game.heroCount()+enemyCount(),seed,board,now,encounter_.ruleset,profile,profile.progression?brakkTrialCurve():ProgressionCurve());
  if(result==CombatError::Ok&&profile.progression){minions_=MinionSequence();ground_.clear();lootRandom_=seed^0x6d2b79f5u;minions_.stage=MinionStage::Fighting;}
  return result;
}
CombatError CombatTrial::stop(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision) {
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  dungeon_.reset();sandbox_.clear();binding_=0;minions_=MinionSequence();ground_.clear();engine_.stop();return CombatError::Ok;
}
CombatError CombatTrial::nextWave(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision){
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(minions_.stage!=MinionStage::Rest||engine_.view().phase!=CombatPhase::Won)return CombatError::Locked;
  if(!minions_.certain||!minions_.heroPlaced||minions_.pendingCorpse>=0)return CombatError::NotReady;
  minions_.defeated=0;++minions_.wave;minions_.stage=MinionStage::Remove;
  // A revision change makes retries harmless before the first placement is observed.
  engine_.rest();return CombatError::Ok;
}
CombatError CombatTrial::finishRun(const GameSession& game,uint8_t controller,uint32_t generation,uint32_t revision){
  const auto error=authorize(game,controller,generation,revision);if(error!=CombatError::Ok)return error;
  if(minions_.stage!=MinionStage::Rest)return CombatError::Locked;
  minions_.stage=MinionStage::Complete;engine_.rest();return CombatError::Ok;
}
void CombatTrial::updateMinions(const TileObservation* board,uint32_t now){
  auto& run=minions_;const auto& state=engine_.view();
  if(run.stage==MinionStage::Inactive||run.stage==MinionStage::Complete||run.stage==MinionStage::Defeat)return;
  if(state.phase==CombatPhase::Lost){run.stage=MinionStage::Defeat;return;}
  if(state.phase==CombatPhase::Setup){run=MinionSequence();ground_.clear();return;}
  const uint8_t id=enemyId(0);const auto& old=state.units[id-1];
  if(run.stage==MinionStage::Fighting&&state.phase==CombatPhase::Won){
    ++run.defeated;++run.kills;
    if(old.tile>=0&&old.tile<TILE_COUNT){
      if(run.drops[old.tile]<UINT16_MAX)++run.drops[old.tile];
      run.pendingCorpse=old.tile;
      const auto item=rollRaiderItem(lootRandom_);if(item)ground_.add(old.tile,item);
    }
    run.stage=run.defeated>=run.total?MinionStage::Rest:MinionStage::Remove;
    if(run.stage==MinionStage::Rest)engine_.completeTestWave();
  }
  run.certain=board!=nullptr;
  if(board)for(int tile=0;tile<TILE_COUNT;++tile){
    if(!usableTile(board[tile])||(knownPiece(board[tile])&&board[tile].match.patternId!=1&&board[tile].match.patternId!=10))run.certain=false;
  }
  const auto& hero=state.units[0];const auto seen=locatePiece(board,hero.pattern);
  run.heroPlaced=seen.presence==PiecePresence::Present&&seen.tile==hero.tile&&seen.facing==hero.facing;
  if(!run.certain||!run.heroPlaced)return;
  const auto enemy=locatePiece(board,old.pattern);
  if(enemy.presence==PiecePresence::Duplicate||enemy.presence==PiecePresence::Uncertain)return;
  if(run.pendingCorpse>=0&&enemy.presence==PiecePresence::Missing)run.pendingCorpse=-1;
  // Collect only on the accepted game position after actual removal. Repeated polls cannot pay twice.
  if(hero.hp&&state.block==CombatBlock::None&&!state.pending.active()&&!state.skills.motion.actor&&
     hero.tile>=0&&hero.tile<TILE_COUNT&&run.pendingCorpse!=hero.tile){
    const uint32_t amount=run.drops[hero.tile];run.drops[hero.tile]=0;
    if(amount){
      run.inventory.gold=amount>UINT32_MAX-run.inventory.gold?UINT32_MAX:run.inventory.gold+amount;
      if(!++run.inventory.sequence)++run.inventory.sequence;
    }
    const auto picked=engine_.collectItems(hero.id,ground_,hero.tile);
    if(picked.count){run.inventory.lastItem=picked.lastItem;run.inventory.lastCount=picked.count;if(!++run.inventory.itemSequence)++run.inventory.itemSequence;}
  }
  if(run.stage!=MinionStage::Remove&&run.stage!=MinionStage::Place)return;
  if(run.stage==MinionStage::Place&&hero.tile==run.tile&&enemy.presence==PiecePresence::Missing)run.stage=MinionStage::Remove;
  if(run.stage==MinionStage::Remove){
    if(enemy.presence!=PiecePresence::Missing)return;
    const auto& map=engine_.geometry();
    for(int attempt=0;attempt<6;++attempt){
      const int direction=(hero.facing+2*run.defeated+attempt)%6;
      const int first=skillStep(map,hero.tile,direction),tile=first<0?-1:skillStep(map,first,direction);
      if(tile<0||!(map.allowed&(uint64_t(1)<<tile))||board[tile].match.kind!=MatchKind::Empty||run.drops[tile])continue;
      run.tile=tile;run.facing=(direction+3)%6;run.stage=MinionStage::Place;break;
    }
    return;
  }
  if(enemy.presence!=PiecePresence::Present||enemy.tile!=run.tile||enemy.facing!=run.facing)return;
  CombatUnit next=old;next.tile=run.tile;next.facing=run.facing;next.target=0;
  if(engine_.reinforce(next,board,now)==CombatError::Ok){run.stage=MinionStage::Fighting;run.tile=run.facing=-1;}
}
}
