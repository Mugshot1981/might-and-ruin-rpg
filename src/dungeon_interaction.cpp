#include "dungeon_run.h"
namespace rpg {
namespace {
bool notice(DungeonInteractionKind kind){return kind==DungeonInteractionKind::RoomIntro||kind==DungeonInteractionKind::Clue||kind==DungeonInteractionKind::Feedback;}
bool beside(const CombatEngine& e,int from,int tile){return combatDistance(e.geometry(),from,tile)==1;}
}
bool DungeonRun::canInteract(const CombatEngine& engine,uint8_t actor,DungeonInteractionKind kind) const {
 const auto& s=engine.view();if(!room_||!certain_||stage_!=DungeonStage::Explore||!engine.dungeonCombat().exploring||engine.dungeonCombat().paused||actor<1||actor>4||actor!=s.active||!s.ap||s.block!=CombatBlock::None||s.pending.active()||s.skills.run.phase!=SkillPhase::None||s.skills.motion.actor||placement_.active()||queued_)return false;
 const auto& hero=s.units[actor-1];const auto seen=engine.pieceSighting(actor);
 if(!hero.id||!hero.hp||hero.team!=CombatTeam::Party||seen.presence!=PiecePresence::Present||seen.tile!=hero.tile||seen.facing!=hero.facing)return false;
 if(kind==DungeonInteractionKind::TableA)return !tableSearched_[0]&&(beside(engine,hero.tile,definition().tile(6))||beside(engine,hero.tile,definition().tile(11)));
 if(kind==DungeonInteractionKind::TableB)return !tableSearched_[1]&&(beside(engine,hero.tile,definition().tile(8))||beside(engine,hero.tile,definition().tile(13)));
 return false;
}
const char* DungeonRun::interactionTitle() const {
 switch(interaction_.kind){
 case DungeonInteractionKind::TableA:return "SEARCH THE FOOD TABLE?";
 case DungeonInteractionKind::TableB:return "SEARCH THE MATERIALS TABLE?";
 case DungeonInteractionKind::RoomIntro:return "THE SORTING ALCOVE";
 case DungeonInteractionKind::Clue:return "ROPE FOUND";
 case DungeonInteractionKind::Feedback:return "THE FOOD TABLE";
 default:return "";
 }
}
const char* DungeonRun::interactionText() const {
 if(interaction_.kind==DungeonInteractionKind::Door){bool remaining=tableFood_!=0;for(auto food:foodDrops_)remaining|=food!=0;return room_&&remaining?"Some provisions remain unsecured. Leave them behind?":"";}
 if(interaction_.kind==DungeonInteractionKind::Cart)return "";
 if(interaction_.kind==DungeonInteractionKind::RoomIntro)return "The passage widens into a chamber thick with the smell of grain and damp earth. Stolen provisions cover a long sorting table. Opposite it, scraps of leather, metal buckles and coiled rope lie in rough piles. The passage beyond is guarded. Fresh drag marks lead from the tables into the darkness.";
 if(interaction_.kind==DungeonInteractionKind::Clue)return "Beneath the leather scraps, you find a sturdy coil of rope. You take it with you.";
 if(interaction_.kind==DungeonInteractionKind::Feedback)return feedback_;
 return "1 AP. Outside combat only.";
}
CombatError DungeonRun::interact(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision,DungeonInteractionKind kind){
 const auto& s=engine.view();if(revision!=s.revision)return CombatError::Stale;
 if(actor<1||actor>4||s.units[actor-1].controller!=controller)return CombatError::NotOwner;
 if(!canInteract(engine,actor,kind))return CombatError::Blocked;
 noticeActor_=actor;
 const auto paid=engine.spendDungeonAction(controller,actor,revision);if(paid!=CombatError::Ok)return paid;
 if(kind==DungeonInteractionKind::TableA){tableSearched_[0]=true;secureFood(tableFood_);feedback_=tableFood_?"You gather the provisions left on the table and secure them for the journey home.":"Only husks and scraps remain. The provisions have already been carried away.";tableFood_=0;notice_=DungeonInteractionKind::Feedback;}
 else if(kind==DungeonInteractionKind::TableB){tableSearched_[1]=true;rope_=true;notice_=DungeonInteractionKind::Clue;}
 return CombatError::Ok;
}
void DungeonRun::updateInteractions(CombatEngine& engine){
 const auto& s=engine.view();
 if(!engine.dungeonCombat().exploring||s.phase!=CombatPhase::Playing){interaction_=DungeonInteraction();cartSeen_=0;return;}
 const DungeonInteractionKind kinds[]={DungeonInteractionKind::TableA,DungeonInteractionKind::TableB};
 for(const auto& hero:s.units)if(hero.id&&hero.team==CombatTeam::Party&&hero.id<=4){
  const uint8_t bit=uint8_t(1)<<(hero.id-1);
  if(!hero.hp||hero.tile!=definition().exit)doorSeen_&=~bit;
  const bool adjacent=!room_&&(beside(engine,hero.tile,definition().tile(10))||beside(engine,hero.tile,definition().tile(11)));
  if(!hero.hp||!adjacent)cartSeen_&=~bit;
  for(int n=0;n<2;++n){const bool at=beside(engine,hero.tile,definition().tile(n?8:6))||beside(engine,hero.tile,definition().tile(n?13:11));if(!at)tableSeen_[n]&=~bit;}
 }
 if(interaction_.active()){
  const auto& hero=s.units[interaction_.actor-1];
  if(interaction_.kind==DungeonInteractionKind::Door){if(!hero.hp||hero.tile!=definition().exit)interaction_=DungeonInteraction();}
  else if(interaction_.kind==DungeonInteractionKind::Cart){if(!canInvestigate(engine,interaction_.actor))interaction_=DungeonInteraction();}
  else if(!notice(interaction_.kind)&&!canInteract(engine,hero.id,interaction_.kind))interaction_=DungeonInteraction();
  if(interaction_.active())return;
 }
 if(!certain_||engine.dungeonCombat().paused||s.block!=CombatBlock::None||s.pending.active()||s.skills.motion.actor||s.skills.run.phase!=SkillPhase::None||s.skills.talents.shockActor||s.skills.talents.pushes||placement_.active()||queued_)return;
 if(introPending_||notice_!=DungeonInteractionKind::None){interaction_.kind=introPending_?DungeonInteractionKind::RoomIntro:notice_;introPending_=false;notice_=DungeonInteractionKind::None;interaction_.actor=noticeActor_?noticeActor_:s.active<=4?s.active:1;noticeActor_=0;}
 if(!interaction_.active())for(const auto& hero:s.units)if(hero.id&&hero.id<=4&&hero.hp&&hero.team==CombatTeam::Party&&hero.tile==definition().exit&&!(doorSeen_&(uint8_t(1)<<(hero.id-1)))){
  const auto seen=engine.pieceSighting(hero.id);if(seen.presence!=PiecePresence::Present||seen.tile!=hero.tile||seen.facing!=hero.facing)continue;
  interaction_.kind=DungeonInteractionKind::Door;interaction_.actor=hero.id;doorSeen_|=uint8_t(1)<<(hero.id-1);break;
 }
 if(!interaction_.active()&&s.active&&s.active<=4&&canInvestigate(engine,s.active)&&!(cartSeen_&(uint8_t(1)<<(s.active-1)))){
  interaction_.kind=DungeonInteractionKind::Cart;interaction_.actor=s.active;cartSeen_|=uint8_t(1)<<(s.active-1);
 }
 if(!interaction_.active()&&s.active&&s.active<=4)for(int n=0;n<2;++n)if(canInteract(engine,s.active,kinds[n])&&!(tableSeen_[n]&(uint8_t(1)<<(s.active-1)))){
  interaction_.kind=kinds[n];interaction_.actor=s.active;tableSeen_[n]|=uint8_t(1)<<(s.active-1);break;
 }
 if(interaction_.active()){if(!++interactionSequence_)++interactionSequence_;interaction_.id=interactionSequence_;}
}
bool DungeonRun::canRespond(const CombatEngine& engine,uint8_t controller) const {
 if(!interaction_.active()||!controller||interaction_.actor<1||interaction_.actor>4)return false;
 const auto& s=engine.view();const auto& hero=s.units[interaction_.actor-1];
 if(!hero.id||hero.controller!=controller||!hero.hp)return false;
 if(notice(interaction_.kind))return certain_&&s.block==CombatBlock::None&&(!engine.dungeonCombat().paused||interaction_.kind==DungeonInteractionKind::RoomIntro);
 return interaction_.kind==DungeonInteractionKind::Door?hero.tile==definition().exit&&canLeave(engine):interaction_.kind==DungeonInteractionKind::Cart?canInvestigate(engine,hero.id):canInteract(engine,hero.id,interaction_.kind);
}
CombatError DungeonRun::respond(CombatEngine& engine,uint8_t controller,uint8_t actor,uint32_t revision,uint32_t id,bool yes){
 const auto& s=engine.view();if(revision!=s.revision||!interaction_.active()||id!=interaction_.id)return CombatError::Stale;
 if(actor!=interaction_.actor||!controller||s.units[actor-1].controller!=controller)return CombatError::NotOwner;
 if(!canRespond(engine,controller))return CombatError::Blocked;
 const auto question=interaction_;if(!yes||notice(question.kind)){interaction_=DungeonInteraction();return CombatError::Ok;}
 const auto result=question.kind==DungeonInteractionKind::Door?nextRoom(engine,controller,actor,revision):question.kind==DungeonInteractionKind::Cart?investigate(engine,controller,actor,revision):interact(engine,controller,actor,revision,question.kind);
 if(result==CombatError::Ok)interaction_=DungeonInteraction();
 return result;
}
}
