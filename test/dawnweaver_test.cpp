#include "dawn_fixture.h"
static void firstHit(){
 CombatFixture f(1);const auto g=trialGeometry();f.seeds[0].characterId=1;f.seeds[4].tile=skillStep(g,f.seeds[0].tile,0);f.seeds[4].stats=CombatStats(200,5);f.put(f.seeds[4].pattern,f.seeds[4].tile,3);
 auto& e=f.engine;assert(e.startDungeonRoom(g,f.seeds,2,123,f.board,0,nullptr,true)==CombatError::Ok);e.beginDungeonCombat(1,false);
 assert(!std::strcmp(e.brakkSkillReason(1,Skill::Faultline),"not-learned"));assert(e.talentPoints(1)==0);
 assert(e.previewSkill(1,1,Skill::Sword,e.view().revision)==CombatError::Ok);const auto run=e.view().skills.run;const int dir=skillDirection(g,f.seeds[0].tile,f.seeds[4].tile);f.now=run.starts+((dir-run.facing+6)%6)*400+200;
 assert(e.hitSkill(1,1,e.view().revision,f.now,f.now)==CombatError::Ok);assert(e.characterProgress(1).level==1&&e.characterProgress(1).xp==0&&e.talentPoints(1)==1);assert(e.canLearnTalents(1));assert(e.learnTalent(1,1,8,e.view().revision)==CombatError::Ok);assert(e.talentPoints(1)==0&&!e.characterProgress(1).firstChoicePending);
 auto& s=const_cast<CombatState&>(e.view());e.endTurn(1,1,s.revision);e.completeEnemyActivation();assert(e.previewSkill(1,1,Skill::Sword,s.revision)==CombatError::Ok);const auto second=s.skills.run;f.now=second.starts+((dir-second.facing+6)%6)*400+200;assert(e.hitSkill(1,1,s.revision,f.now,f.now)==CombatError::Ok);assert(e.talentPoints(1)==0&&e.characterProgress(1).level==1);
}
static void spells(){
 DawnFixture f;auto& e=f.engine;f.unlock(1,8);f.unlock(1,9);f.unlock(1,10);f.unlock(2,10);e.beginDungeonCombat(1,false);
 const auto before=e.view().units[4].hp;f.aim(1,Skill::Sunlance,5);f.now=e.view().skills.run.starts+1199;f.tick();BoardOverlay light;brakkSkillFeedback(e,light);const int target=e.view().units[0].tile;
 assert(light.tiles[target].active&&light.tiles[target].individual&&light.tiles[target].leds[0].green>=245&&"Dawn crit is visibly bright green around the caster.");
 f.hit(1);assert(e.view().units[4].hp==before-21&&e.view().skills.ready[0][12]==e.view().skills.turns[0]+1);assert(e.previewSkill(1,1,Skill::Sunlance,e.view().revision)!=CombatError::Ok);
 f.advance(1);f.aim(1,Skill::DazzlingLight,5);f.hit(1,1300);assert(e.dazzleReduction(5)==20);assert(e.view().skills.talents.dazzles[0].turns==2);
 assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);assert(e.view().active==2);f.aim(2,Skill::DazzlingLight,5);f.hit(2);assert(e.dazzleReduction(5)==25&&"Marks use the strongest reduction rather than stacking.");
 f.next(1);assert(e.dazzleReduction(5)==25);f.advance(1);assert(e.dazzleReduction(5)==0&&"Marks end after two target activations, not two party turns.");
 auto& state=const_cast<CombatState&>(e.view());state.units[0].hp=30;state.units[1].hp=40;
 f.aim(1,Skill::MendingLight,1);f.hit(1);assert(state.units[0].hp==42&&state.skills.ready[0][13]==state.skills.turns[0]+3);
 f.advance(1);assert(!std::strcmp(e.brakkSkillReason(1,Skill::MendingLight),"cooldown"));f.advance(1);f.advance(1);
 f.aim(1,Skill::MendingLight,2);f.hit(1,1700);assert(state.units[1].hp==48);
 f.advance(1);const auto hp=state.units[4].hp;f.aim(1,Skill::Sunlance,5);f.now=state.skills.run.starts+3751;f.tick();assert(state.skills.run.phase==SkillPhase::None&&state.units[4].hp==hp&&state.skills.timingFault==3&&state.ap==1);
}

static void upgradesAndSafety(){
 {DawnFixture f;auto& e=f.engine;f.unlock(1,8);f.unlock(1,11);f.unlock(1,12);auto& state=const_cast<CombatState&>(e.view());state.units[4].stats.armor=300;state.units[4].stats.ward=100;e.beginDungeonCombat(1,false);f.aim(1,Skill::Sunlance,5);const auto hp=state.units[4].hp;f.hit(1);assert(state.units[4].hp==hp-13);f.advance(1);f.aim(1,Skill::Sunlance,5);const auto next=state.units[4].hp;f.hit(1,0);assert(state.units[4].hp==next-6);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,9);f.unlock(1,13);f.unlock(1,14);auto& state=const_cast<CombatState&>(e.view());state.units[1].hp=30;int target=-1;for(int tile=0;tile<TILE_COUNT;++tile){if(skillDistance(e.geometry(),state.units[0].tile,tile)!=4)continue;state.units[1].tile=tile;f.put(2,tile,state.units[1].facing);if((e.dawnArea(1,Skill::MendingLight,true)&(uint64_t(1)<<tile))){target=tile;break;}}assert(target>=0);f.tick();e.beginDungeonCombat(1,false);f.aim(1,Skill::MendingLight,2);f.hit(1);assert(state.units[1].hp==45&&state.skills.ready[0][13]==state.skills.turns[0]+3);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,10);f.unlock(1,15);f.unlock(1,16);e.beginDungeonCombat(1,false);f.aim(1,Skill::DazzlingLight,5);f.hit(1);assert(e.dazzleReduction(5)==30&&e.view().skills.talents.dazzles[0].turns==3);}
 {DawnFixture f;auto& e=f.engine;f.unlock(1,8);e.beginDungeonCombat(1,false);f.aim(1,Skill::Sunlance,5);const int tile=e.view().units[4].tile;const auto ap=e.view().ap;const auto hp=e.view().units[4].hp;f.board[tile].fresh=false;f.tick();assert(e.view().block==CombatBlock::Sensors&&e.view().skills.run.phase==SkillPhase::Preview&&e.view().ap==ap&&e.view().units[4].hp==hp);f.board[tile].fresh=true;f.tick();assert(e.view().units[4].hp==hp&&e.view().ap==ap);}
}
static void actualReduction(bool guardian){
 DawnFixture f;auto& e=f.engine;f.unlock(1,10);auto& state=const_cast<CombatState&>(e.view());if(guardian){state.units[4].ai=CombatAi::Guardian;auto& mob=const_cast<DungeonCombatState&>(e.dungeonCombat()).mobs[4];mob.windup=true;mob.origin=state.units[4].tile;mob.facing=state.units[4].facing;mob.area=uint64_t(1)<<state.units[0].tile;}
 e.beginDungeonCombat(1,false);f.aim(1,Skill::DazzlingLight,5);f.hit(1);assert(e.endTurn(1,1,state.revision)==CombatError::Ok);assert(e.endTurn(1,2,state.revision)==CombatError::Ok);assert(state.active==5);const auto hp=state.units[0].hp;f.tick(650);if(!guardian)f.tick(1900);assert(hp-state.units[0].hp==(guardian?20u:4u));
}

static void independentOrders(){
 DawnFixture f;auto& e=f.engine;f.unlock(2,8);f.unlock(2,9);f.unlock(2,10);e.beginDungeonCombat(1,false);assert(e.endTurn(1,1,e.view().revision)==CombatError::Ok);assert(e.view().active==2);const uint8_t order[]={12,13,14,1,10,11};const auto ap=e.view().ap;assert(e.setSkillOrder(1,2,order,e.view().revision)==CombatError::Ok&&"An owned level6hero must use their own level and talents when saving their bar.");assert(e.skillOrder(2)[0]==12&&e.skillOrder(1)[0]==1&&e.view().ap==ap);const uint8_t incomplete[]={1,10,11,0,0,0};assert(e.setSkillOrder(1,2,incomplete,e.view().revision)==CombatError::Invalid&&e.skillOrder(2)[0]==12);
}
int main(){independentOrders();firstHit();spells();upgradesAndSafety();actualReduction(false);actualReduction(true);std::cout<<"Dawnweaver: neutral first point once, physical selection, visible crit, magic damage, bounded self/ally heal, cooldowns, strongest mark/expiry, no-tap miss, upgrades/Ward/range4/uncertainty and actual ordinary/Bash reduction passed\n";}
