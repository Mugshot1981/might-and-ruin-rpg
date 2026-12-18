#include "combat_engine.h"
#include "combat_profile.h"
#include <algorithm>
namespace rpg {
CombatError CombatEngine::startDungeonRoom(CombatGeometry map,const CombatUnit* seeds,uint8_t count,uint32_t seed,const TileObservation* board,uint32_t now,const DungeonPartyCarry* carry,bool fresh){
 if(state_.phase!=CombatPhase::Setup)return CombatError::Locked;
 const auto old=map_;map_=map;dungeon_=DungeonCombatState();BrakkProfile profile;profile.progression=true;const uint8_t order[]={1,10,11,12,13,14};for(int n=0;n<6;++n)profile.order[n]=order[n];
 if(carry&&carry->valid)for(int i=0;i<6;++i)profile.order[i]=carry->order[i];
 const auto result=start(seeds,count,seed,board,now,CombatRuleset::Dungeon,profile,brakkTrialCurve());
 if(result!=CombatError::Ok){map_=old;dungeon_=DungeonCombatState();return result;}
 if(fresh)for(const auto& u:state_.units)if(u.id&&u.team==CombatTeam::Party){resetCharacterProgress(u.characterId);for(int n=0;n<3;++n)equipment_[u.characterId-1].receive(24);applyEquipment(u.id);}
 if(carry&&carry->valid){
  for(auto& u:state_.units)if(u.id&&u.team==CombatTeam::Party){const auto& saved=carry->heroes[u.id-1];u.hp=std::min(saved.hp,u.stats.maxHp);u.removed=!u.hp;state_.skills.turns[u.id-1]=carry->turns[u.id-1];for(int skill=0;skill<SKILL_COUNT;++skill)state_.skills.ready[u.id-1][skill]=carry->ready[u.id-1][skill];}
 }
 state_.brakk.level=characterProgress(state_.units[state_.active-1].characterId).level;bump();return CombatError::Ok;
}
DungeonPartyCarry CombatEngine::captureDungeonParty() const {
 DungeonPartyCarry out;if(state_.ruleset!=CombatRuleset::Dungeon)return out;out.valid=true;
 for(const auto& u:state_.units)if(u.id&&u.team==CombatTeam::Party&&u.id<=4){out.heroes[u.id-1]=u;out.turns[u.id-1]=state_.skills.turns[u.id-1];for(int skill=0;skill<SKILL_COUNT;++skill)out.ready[u.id-1][skill]=state_.skills.ready[u.id-1][skill];}
 for(int n=0;n<6;++n)out.order[n]=state_.brakk.order[n];
 return out;
}
void CombatEngine::beginDungeonCombat(uint8_t actor,bool opening){
 if(state_.ruleset!=CombatRuleset::Dungeon||!dungeon_.exploring||state_.phase!=CombatPhase::Playing)return;
 bool enemies=false;for(const auto& u:state_.units)enemies=enemies||(u.id&&u.hp&&u.team==CombatTeam::Enemy);if(!enemies)return;
 if(!actor||actor>4||!state_.units[actor-1].id||!state_.units[actor-1].hp||state_.units[actor-1].team!=CombatTeam::Party){actor=0;for(const auto& u:state_.units)if(u.id&&u.hp&&u.team==CombatTeam::Party){actor=u.id;break;}}
 if(!actor)return;
 const bool same=actor==state_.active;uint8_t at=0;state_.order[at++]=actor;
 for(const auto& u:state_.units)if(u.id&&u.team==CombatTeam::Party&&u.id!=actor)state_.order[at++]=u.id;
 for(const auto& u:state_.units)if(u.id&&u.team==CombatTeam::Enemy)state_.order[at++]=u.id;
 dungeon_.exploring=false;state_.index=0;
 if(same){state_.active=actor;state_.ap=2;state_.attacked=false;state_.pending=CombatMotion();state_.skills.intent=BossIntent();}
 else beginTurn();
 if(opening){state_.ap=1;state_.attacked=true;}
 aiSince_=now_;bump();
}
void CombatEngine::pauseDungeon(bool paused,bool sensors){
 if(state_.ruleset!=CombatRuleset::Dungeon)return;
 if(dungeon_.paused!=paused){dungeon_.paused=paused;bump();}
 if(sensors){if(state_.skills.run.phase==SkillPhase::Timing){state_.skills.run.phase=SkillPhase::Preview;state_.skills.timingFault=1;bump();}setBlock(CombatBlock::Sensors);}
 else if(state_.block==CombatBlock::Sensors&&!state_.recovery)setBlock(CombatBlock::None);
}
void CombatEngine::setDungeonIncoming(uint8_t count){if(dungeon_.incoming!=count){dungeon_.incoming=count;bump();}refreshDungeonBattle();}
uint16_t CombatEngine::takeDungeonCalls(){const auto value=dungeon_.calls;dungeon_.calls=0;return value;}
void CombatEngine::refreshDungeonBattle(){
 if(state_.ruleset!=CombatRuleset::Dungeon||state_.phase!=CombatPhase::Playing)return;
 bool party=false,enemy=false;
 for(const auto& u:state_.units)if(u.id&&u.hp){if(u.team==CombatTeam::Party)party=true;else enemy=true;}
 if(!party){state_.phase=CombatPhase::Lost;state_.active=state_.ap=0;state_.pending=CombatMotion();state_.skills.run=SkillRun();state_.skills.motion=SkillMotion();dungeon_.pushes=0;bump();return;}
 if(!state_.sandbox&&!enemy&&!dungeon_.incoming&&!dungeon_.calls&&!dungeon_.exploring){dungeon_.exploring=true;bump();}
}
CombatError CombatEngine::requestWorkerStep(uint8_t actor,int tile,int facing){
 if(state_.ruleset!=CombatRuleset::Dungeon||actor!=state_.active||actor<1||actor>COMBAT_MAX_UNITS||dungeon_.paused||state_.block!=CombatBlock::None||state_.pending.active()||skillBusy())return CombatError::Blocked;
 const auto& u=state_.units[actor-1];if(u.ai!=CombatAi::Worker||(!dungeon_.exploring&&!dungeon_.mobs[actor-1].courier)||!state_.ap||tile<0||tile>=TILE_COUNT||facing<0||facing>5||!(map_.allowed&(uint64_t(1)<<tile)))return CombatError::Invalid;
 if(tile!=u.tile&&combatDirection(map_,u.tile,tile)<0)return CombatError::Invalid;
 if(!freeSkillTile(tile,actor)||!certainTile(tile))return CombatError::NotReady;
 state_.pending.actor=actor;state_.pending.kind=tile==u.tile?CombatAction::Turn:CombatAction::Move;state_.pending.to=tile;state_.pending.facing=facing;state_.pending.cost=1;setBlock(CombatBlock::Moving,actor);bump();return CombatError::Ok;
}
void CombatEngine::completeEnemyActivation(){if(state_.phase==CombatPhase::Playing&&state_.active&&state_.units[state_.active-1].team==CombatTeam::Enemy&&!skillBusy()){state_.ap=0;bump();nextTurn();}}
CombatError CombatEngine::spawnDungeonEnemy(const CombatUnit& enemy,const TileObservation* board,uint32_t now){
 if(state_.ruleset!=CombatRuleset::Dungeon||state_.phase!=CombatPhase::Playing||!board||enemy.id<1||enemy.id>COMBAT_MAX_UNITS||state_.units[enemy.id-1].id||enemy.team!=CombatTeam::Enemy||(enemy.ai!=CombatAi::Guardian&&enemy.ai!=CombatAi::Worker&&enemy.ai!=CombatAi::Burrower&&enemy.ai!=CombatAi::Venomweaver)||!enemy.stats.maxHp||!enemy.stats.damage||enemy.tile<0||enemy.tile>=TILE_COUNT||!(map_.allowed&(uint64_t(1)<<enemy.tile)))return CombatError::Invalid;
 const auto seen=locatePiece(board,enemy.pattern);if(seen.presence!=PiecePresence::Present||seen.tile!=enemy.tile||seen.facing!=enemy.facing)return CombatError::NotReady;
 for(int t=0;t<TILE_COUNT;++t)if(!usableTile(board[t]))return CombatError::NotReady;
 for(int tile=0;tile<TILE_COUNT;++tile)if(knownPiece(board[tile])){bool found=board[tile].match.patternId==enemy.pattern;for(const auto& u:state_.units)found=found||(u.id&&u.hp&&u.pattern==board[tile].match.patternId);if(!found)return CombatError::NotReady;}
 for(const auto& u:state_.units)if(u.id){if(u.pattern==enemy.pattern)return CombatError::PatternUsed;if(combatPresent(u)){const auto p=locatePiece(board,u.pattern);if(p.presence!=PiecePresence::Present||p.tile!=u.tile||p.facing!=u.facing||u.tile==enemy.tile)return CombatError::NotReady;}}
 state_.units[enemy.id-1]=enemy;state_.units[enemy.id-1].hp=enemy.stats.maxHp;state_.order[state_.unitCount++]=enemy.id;dungeon_.mobs[enemy.id-1]=DungeonMobState();dungeon_.mobs[enemy.id-1].arrivedRound=state_.round;
 for(int t=0;t<TILE_COUNT;++t)board_[t]=board[t];
 now_=now;bump();return CombatError::Ok;
}
void CombatEngine::finishDungeon(){if(state_.ruleset==CombatRuleset::Dungeon&&dungeon_.exploring&&!skillBusy()&&state_.block==CombatBlock::None){state_.phase=CombatPhase::Won;state_.active=state_.ap=0;bump();}}
CombatError CombatEngine::claimDungeonItem(uint8_t actor,uint8_t item){
 if(state_.ruleset!=CombatRuleset::Dungeon||!dungeon_.exploring||actor<1||actor>4||!state_.units[actor-1].id||skillBusy()||state_.block!=CombatBlock::None)return CombatError::Blocked;
 if(equipment_[state_.units[actor-1].characterId-1].receive(item)!=EquipmentError::Ok)return CombatError::EquipmentFull;
 bump();return CombatError::Ok;
}
void CombatEngine::setDungeonCourier(uint8_t actor,bool fighting){
 if(state_.ruleset!=CombatRuleset::Dungeon||actor<1||actor>COMBAT_MAX_UNITS||state_.units[actor-1].ai!=CombatAi::Worker)return;
 dungeon_.mobs[actor-1].courier=true;dungeon_.mobs[actor-1].courierFight=fighting;
}
CombatError CombatEngine::escapeDungeonEnemy(uint8_t actor){
 if(state_.ruleset!=CombatRuleset::Dungeon||actor!=state_.active||actor<1||actor>COMBAT_MAX_UNITS||skillBusy()||state_.block!=CombatBlock::None||state_.pending.active())return CombatError::Blocked;
 auto& unit=state_.units[actor-1];const auto seen=pieceSighting(actor);
 if(!unit.hp||unit.team!=CombatTeam::Enemy||!dungeon_.mobs[actor-1].courier||seen.presence!=PiecePresence::Present||seen.tile!=unit.tile||seen.facing!=unit.facing)return CombatError::NotReady;
 unit.hp=0;unit.killedBy=0;unit.experienceAwarded=true;unit.removed=false;state_.ap=0;cleanTalents();refreshDungeonBattle();nextTurn();setBlock(CombatBlock::Remove,actor);bump();return CombatError::Ok;
}
CombatError CombatEngine::spendDungeonAction(uint8_t controller,uint8_t actor,uint32_t revision){
 const auto error=authorize(controller,actor,revision);if(error!=CombatError::Ok)return error;
 if(state_.ruleset!=CombatRuleset::Dungeon||!dungeon_.exploring||skillBusy()||state_.pending.active())return CombatError::Blocked;
 --state_.ap;bump();afterAction();return CombatError::Ok;
}

}
