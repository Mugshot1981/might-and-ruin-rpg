#include "combat_feedback.h"
#include "combat_trial.h"
namespace rpg {
namespace {
void mark(BoardOverlay& overlay,int tile,uint8_t red,uint8_t green,uint8_t blue,int facing=-1) {
  if(tile<0 || tile>=TILE_COUNT)return;
  auto& p=overlay.tiles[tile];p.active=true;p.red=red;p.green=green;p.blue=blue;p.facing=facing;
}
void destinationCue(BoardOverlay& overlay,int tile,int face,uint32_t now,bool turnOnly=false){
  if(tile<0||tile>=TILE_COUNT||face<0||face>5)return;
  static const int ledForFacing[6]={0,5,4,3,2,1};const int head=(now/140)%6;
  auto& destination=overlay.tiles[tile];destination=BoardPixelHint();destination.active=destination.individual=true;destination.facing=face;
  const uint8_t pulse=uint8_t(16+((now/160)%4)*5);
  for(int led=0;led<6;++led){auto& p=destination.leds[led];p.red=pulse/2;p.green=pulse;p.blue=pulse+10;
    if(turnOnly&&led==head){p.red=18;p.green=40;p.blue=60;}
  }
  auto& facing=destination.leds[ledForFacing[face]];facing.red=facing.green=facing.blue=255;

}
}
EnemyMotionCue enemyMotionCue(const CombatEngine& engine){
  EnemyMotionCue cue;const auto& s=engine.view();const auto& k=s.skills;
  if(s.phase!=CombatPhase::Playing||s.recovery||
     (s.block!=CombatBlock::None&&s.block!=CombatBlock::Moving))return cue;
  if(s.pending.active()){
    cue.actor=s.pending.actor;cue.kind=s.pending.kind;cue.to=s.pending.to;cue.facing=s.pending.facing;
  }else if(k.motion.actor){
    // Keep the approved first crack impact before requesting an Upheaval placement.
    if(k.motion.talent==static_cast<uint8_t>(Talent::Upheaval)&&k.effect.skill==Skill::Faultline&&uint32_t(engine.now()-k.effect.started)<420)return cue;
    cue.actor=k.motion.actor;cue.kind=k.motion.turnOnly?CombatAction::Turn:CombatAction::Move;cue.to=k.motion.to;cue.facing=k.motion.facing;
  }
  if(!cue.actor||cue.actor>COMBAT_MAX_UNITS)return EnemyMotionCue();
  const auto& u=s.units[cue.actor-1];
  if(!u.id||!u.hp||u.team!=CombatTeam::Enemy||cue.to<0||cue.to>=TILE_COUNT||cue.facing<0||cue.facing>5||!engine.certainTile(cue.to))return EnemyMotionCue();
  const auto seen=engine.pieceSighting(cue.actor);
  if(seen.presence!=PiecePresence::Present&&seen.presence!=PiecePresence::Missing)return EnemyMotionCue();
  cue.from=u.tile;cue.lifted=seen.presence==PiecePresence::Missing&&engine.certainTile(u.tile);
  if(!engine.certainTile(cue.from))return EnemyMotionCue();
  return cue;
}
void guardianTelegraphFeedback(const CombatEngine& engine,BoardOverlay& overlay,uint32_t now){
 const auto& state=engine.view();
 if(state.sandboxPaused||engine.rangeView().actor||state.block!=CombatBlock::None||state.pending.active()||state.skills.motion.actor||state.skills.run.phase!=SkillPhase::None||
    (state.skills.effect.sequence&&uint32_t(now-state.skills.effect.started)<900))return;
 for(const auto& unit:state.units)if(unit.id&&unit.hp&&unit.ai==CombatAi::Guardian){const auto& action=engine.dungeonCombat().mobs[unit.id-1];
  if(action.windup)for(int tile=0;tile<TILE_COUNT;++tile)if(action.area&(uint64_t(1)<<tile)){auto& ring=overlay.tiles[tile];ring=BoardPixelHint();ring.active=true;ring.red=now/180%2?180:60;ring.green=70;ring.blue=3;}}
}
bool enemyMotionFeedback(const CombatEngine& engine,BoardOverlay& overlay){
  const auto cue=enemyMotionCue(engine);
  if(!cue.actor){
    const auto& s=engine.view();const uint8_t actor=s.pending.active()?s.pending.actor:s.skills.motion.actor;
    if(actor&&actor<=COMBAT_MAX_UNITS&&s.units[actor-1].team==CombatTeam::Enemy&&
       (s.block==CombatBlock::None||s.block==CombatBlock::Moving)){
      const auto seen=engine.pieceSighting(actor);const int from=s.units[actor-1].tile,to=s.pending.active()?s.pending.to:s.skills.motion.to;
      if(!engine.certainTile(from)||!engine.certainTile(to)||seen.presence==PiecePresence::Uncertain||seen.presence==PiecePresence::Duplicate){
        if(to>=0&&to<TILE_COUNT&&to!=from)overlay.tiles[to]=BoardPixelHint();
        if(from>=0&&from<TILE_COUNT){overlay.tiles[from]=BoardPixelHint();mark(overlay,from,150,0,90);}
        return true;
      }
    }
    return false;
  }
  const uint32_t now=engine.now();const int head=(now/140)%6;
  if(cue.from!=cue.to){
    auto& source=overlay.tiles[cue.from];source=BoardPixelHint();
    if(!cue.lifted){source.active=source.individual=true;
      for(int led=0;led<6;++led){auto& p=source.leds[led];p.red=4;p.green=12;p.blue=20;
        if(led==head){p.red=35;p.green=145;p.blue=205;}else if(led==(head+5)%6){p.red=18;p.green=70;p.blue=100;}}
    }
  }
  destinationCue(overlay,cue.to,cue.facing,now,cue.kind==CombatAction::Turn);
  return true;
}
void combatFeedback(const CombatEngine& engine,const PieceSighting* enemies,uint8_t count,BoardOverlay& overlay) {
  overlay=BoardOverlay();const auto& s=engine.view();
  if(trialSkillFeedback(engine,overlay)){enemyMotionFeedback(engine,overlay);return;}
  if(enemies)for(uint8_t i=0;i<count && i<COMBAT_MAX_UNITS;++i) {
    const auto& enemy=enemies[i];
    if(enemy.presence==PiecePresence::Present)mark(overlay,enemy.tile,140,32,28,enemy.facing);
  }
  if(s.phase!=CombatPhase::Playing)return;
  if(s.block==CombatBlock::Restore || s.block==CombatBlock::Sensors || s.block==CombatBlock::Remove) {
    for(const auto& u:s.units)if(u.id && (!s.blockedActor || u.id==s.blockedActor))
      mark(overlay,u.tile,150,0,90,u.facing);
    return;
  }
  const auto& active=s.units[s.active-1];
  if(s.pending.active()) {
    mark(overlay,active.tile,110,25,15,active.facing);
    mark(overlay,s.pending.to,190,65,20,s.pending.facing);enemyMotionFeedback(engine,overlay);return;
  }
  uint8_t costs[TILE_COUNT]={};
  if(s.block==CombatBlock::Moving)engine.moves(costs);
  for(uint8_t t=0;t<TILE_COUNT;++t) {
    if(costs[t]==1)mark(overlay,t,15,100,35);
    else if(costs[t]==2)mark(overlay,t,125,75,10);
  }
  mark(overlay,active.tile,150,120,40,active.facing);
}
bool minionPlacementFeedback(const CombatTrial& trial,BoardOverlay& overlay){
  const auto& run=trial.minions();
  if(run.stage!=MinionStage::Remove&&run.stage!=MinionStage::Place&&run.stage!=MinionStage::Rest)return false;
  const auto& engine=trial.engine();const auto& state=engine.view();
  if(state.skills.effect.sequence&&uint32_t(engine.now()-state.skills.effect.started)<900)return false;
  overlay=BoardOverlay();overlay.hideKnown=true;
  const auto& hero=state.units[0];
  mark(overlay,hero.tile,run.heroPlaced?10:150,run.heroPlaced?45:0,run.heroPlaced?65:90,hero.facing);
  if(run.stage==MinionStage::Remove){for(const auto& enemy:state.units)if(enemy.id&&enemy.team==CombatTeam::Enemy&&!enemy.hp)mark(overlay,enemy.tile,150,0,90,enemy.facing);}
  else if(run.stage==MinionStage::Place&&run.certain&&run.heroPlaced)destinationCue(overlay,run.tile,run.facing,engine.now());
  return true;
}
}

namespace rpg {
void hiveFeedback(const CombatEngine& engine,BoardOverlay& overlay,uint32_t now){
 const auto& s=engine.view();const auto& k=s.skills;const auto& h=engine.hive();
 if(s.phase!=CombatPhase::Playing||engine.dungeonCombat().paused)return;
 const auto motion=engine.burrowerMotion();
 if(motion.actor&&s.block==CombatBlock::Moving){auto& ring=overlay.tiles[motion.tile];ring=BoardPixelHint();ring.active=ring.individual=true;for(int n=0;n<6;++n){ring.leds[n].red=5;ring.leds[n].green=n==int(now/140%6)?175:25;ring.leds[n].blue=n==int(now/140%6)?220:65;}if(motion.facing>=0){const int led[6]={0,5,4,3,2,1};auto& p=ring.leds[led[motion.facing]];p.red=p.green=p.blue=240;}return;}
 if(engine.rangeView().actor||s.block!=CombatBlock::None||s.pending.active()||k.motion.actor||k.run.phase!=SkillPhase::None)return;
 const bool effect=h.effectSequence&&h.effectSequence==k.effect.sequence&&uint32_t(now-k.effect.started)<900;
 if(k.effect.sequence&&uint32_t(now-k.effect.started)<900&&!effect)return;
 const int facingLed[6]={0,5,4,3,2,1};
 auto light=[&](int tile,uint8_t red,uint8_t green,uint8_t blue){
  if(tile<0||tile>=TILE_COUNT||!(engine.geometry().allowed&(uint64_t(1)<<tile)))return;
  auto& ring=overlay.tiles[tile];ring=BoardPixelHint();ring.active=ring.individual=true;
  for(int n=0;n<6;++n){ring.leds[n].red=red;ring.leds[n].green=green;ring.leds[n].blue=blue;}
  for(const auto& u:s.units)if(combatPresent(u)&&u.tile==tile&&u.facing>=0&&u.facing<6){auto& face=ring.leds[facingLed[u.facing]];face.red=face.green=face.blue=235;}
 };
 for(const auto& pool:h.pools)if(pool.owner)for(int tile=0;tile<TILE_COUNT;++tile)if(pool.area&(uint64_t(1)<<tile))light(tile,25,now/240%2?145:90,4);
 for(const auto& u:s.units)if(u.id&&u.hp&&u.ai==CombatAi::Venomweaver){const auto& r=engine.dungeonCombat().mobs[u.id-1];if(r.windup)for(int tile=0;tile<TILE_COUNT;++tile)if(r.area&(uint64_t(1)<<tile))light(tile,now/180%2?180:70,now/180%2?145:65,3);}
 for(const auto& u:s.units)if(u.id&&u.hp&&u.submerged){const auto& r=h.burrowers[u.id-1];for(int tile=0;tile<TILE_COUNT;++tile)if(r.trail&(uint64_t(1)<<tile))light(tile,now/180%2?70:35,35,5);if(r.stage==BurrowStage::Warning||r.stage==BurrowStage::Place){light(r.exit,180,100,5);light(r.victim,185,35,5);}}
 if(engine.hive().casting==HiveAbility::VenomSpit)for(int tile=0;tile<TILE_COUNT;++tile)if(k.intent.area&(uint64_t(1)<<tile))light(tile,65,160,5);
 if(effect)for(int tile=0;tile<TILE_COUNT;++tile)if(k.effect.area&(uint64_t(1)<<tile)){
  if(h.effect==HiveAbility::HiveFrenzy)light(tile,185,135,35);
  else if(h.effect==HiveAbility::Burrow||h.effect==HiveAbility::TunnelWarning)light(tile,160,100,5);
  else light(tile,35,175,5);
 }
}
}
