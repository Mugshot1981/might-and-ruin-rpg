#include "dungeon_narration.h"
#include "combat_engine.h"
namespace rpg {
bool dungeonNarrationReady(const CombatEngine& engine){
 const auto& s=engine.view();
 return s.phase==CombatPhase::Playing&&s.block==CombatBlock::None&&!s.pending.active()&&!s.skills.motion.actor&&s.skills.run.phase==SkillPhase::None&&!s.skills.talents.shockActor&&!s.skills.talents.pushes&&(!s.skills.effect.sequence||uint32_t(engine.now()-s.skills.effect.started)>=1000);
}
const char* dungeonNarrationText(uint8_t cue){
 static const char* const text[]={"",
 "The passage opens into a low chamber, heavy with the smell of damp earth. A battered cart stands in the centre, piled with crates and torn sacks. From behind it comes a dry clicking, followed by the scrape of claws against stone. Narrow gaps run along either side of the cart. At the far end, a doorway leads deeper into the hive.",
 "The clicking stops. A worker lifts its head, its feelers twitching. It fixes on you, then lowers its body, claws spread wide. You've been seen.",
 "The worker goes rigid, its feelers trembling. No cry escapes it—but from beyond the doorway comes the heavy scrape of armoured footsteps.",
 "Most of the cart has already been emptied. Among the torn sacks, you find a shortbow and one remaining bag of provisions. Fresh drag marks lead towards the far doorway. The rest of the food has been carried deeper into the burrow."};
 return cue<=4?text[cue]:text[0];
}
}
