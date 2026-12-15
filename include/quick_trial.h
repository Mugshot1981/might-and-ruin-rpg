#pragma once
#include "combat_trial.h"
namespace rpg {
struct QuickPlacement {
  PieceSighting pieces[3];bool ready=false;const char* message="Place Brakk, Veyra and Solar Arcanist.";
};
QuickPlacement inspectQuickTrial(const TileObservation* board);
QuickPlacement inspectBrakkTrial(const TileObservation* board);
CombatError startBrakkTrial(GameSession& game,CombatTrial& trial,const char* key,uint32_t generation,
                           const TileObservation* board,uint32_t seed,uint32_t now,BrakkProfile profile=BrakkProfile(),bool restart=false);
CombatError startQuickTrial(GameSession& game,CombatTrial& trial,const char* key,uint32_t generation,
                           const TileObservation* board,uint32_t seed,uint32_t now);
}
