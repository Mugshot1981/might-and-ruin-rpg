#pragma once
#include "board_service.h"
#include "combat_engine.h"
#include "piece_binding.h"
namespace rpg {
class CombatTrial;
struct EnemyMotionCue {
  uint8_t actor=0;
  CombatAction kind=CombatAction::None;
  int8_t from=-1,to=-1,facing=-1;
  bool lifted=false;
};
EnemyMotionCue enemyMotionCue(const CombatEngine& engine);
bool enemyMotionFeedback(const CombatEngine& engine,BoardOverlay& overlay);
bool minionPlacementFeedback(const CombatTrial& trial,BoardOverlay& overlay);
void combatFeedback(const CombatEngine& engine,const PieceSighting* enemies,uint8_t count,BoardOverlay& overlay);
bool trialSkillFeedback(const CombatEngine& engine,BoardOverlay& overlay);
bool brakkSkillFeedback(const CombatEngine& engine,BoardOverlay& overlay);
}
