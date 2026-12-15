#include "support/combat_fixture.h"
int main(){
 CombatFixture f(1);f.seeds[4].stats.maxHp=1000;f.seeds[0].stats.maxHp=1000;f.start(1);
 auto rev=f.engine.view().revision;
 require(f.engine.attack(1,1,5,rev)==rpg::CombatError::Ok,"Hero must hit");
 const auto& hit=f.engine.view().damageEvents[0];require(hit.id==1&&hit.actor==1&&hit.target==5&&hit.amount>0,"Actual hero damage event must be retained");
 auto amount=hit.amount;f.engine.endTurn(1,1,f.engine.view().revision);
 for(int i=0;i<8;++i){f.tick(2000);auto p=f.engine.view().pending;if(p.active())f.put(f.engine.view().units[p.actor-1].pattern,p.to,p.facing);}
 require(f.engine.view().damageSequence>=2,"AI attack must create damage feedback");
 require(f.engine.view().damageEvents[0].amount==amount,"A later end-turn must not erase the previous hit");
 bool mob=false;for(const auto& e:f.engine.view().damageEvents)mob=mob||(e.id&&e.actor==5&&e.target==1&&e.amount>0);
 require(mob,"Actual monster damage event must be retained");
}
