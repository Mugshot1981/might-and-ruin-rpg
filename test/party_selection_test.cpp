#include "game_session.h"
#include <cassert>
#include <iostream>
using namespace rpg;
int main(){
 GameSession s;uint8_t id=0;assert(s.join("10000000000000000000000000000001",id)==SessionError::Ok);
 assert(s.join("20000000000000000000000000000002",id)==SessionError::Ok);
 const uint8_t chars[]={3,1,4,2},owners[]={2,1,2,1};
 assert(s.createParty(1,0,4,chars,owners)==SessionError::Ok);
 assert(s.hero(1)->id==1&&s.hero(1)->characterId==3&&s.hero(1)->controller==2&&!s.hero(1)->pattern);
 for(uint8_t i=0;i<4;++i)assert(s.hero(i+1)->characterId==chars[i]&&s.hero(i+1)->controller==owners[i]);
 assert(s.beginBinding(1,1,1)==SessionError::NotOwner);assert(s.beginBinding(2,1,1)==SessionError::Ok);
 const uint8_t duplicate[]={3,3},valid[]={4,2},badOwner[]={1,3},goodOwner[]={1,2};
 assert(s.createParty(1,1,2,duplicate,goodOwner)==SessionError::InvalidHero);
 assert(s.createParty(1,1,2,valid,badOwner)==SessionError::UnknownController);
 assert(s.generation()==1&&s.heroCount()==4&&s.bindingHero()==1);
 assert(s.createParty(2,1,2,valid,goodOwner)==SessionError::NotHost);
 assert(s.createParty(1,0,2,valid,goodOwner)==SessionError::StaleSession);
 const uint8_t nim[]={3},solo[]={1};assert(s.createParty(1,1,1,nim,solo)==SessionError::Ok);
 assert(s.heroCount()==1&&s.hero(1)->characterId==3&&s.hero(1)->id==1&&s.hero(1)->controller==1);
 std::cout<<"Party identities: arbitrary profiles, real phone ownership, unique profiles, invalid/stale/nonhost atomic refusal passed\n";
}
