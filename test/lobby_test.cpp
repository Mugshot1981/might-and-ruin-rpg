#include "game_session.h"
#include <cassert>
#include <iostream>
using namespace rpg;
static const char* k[]={"10000000000000000000000000000001","20000000000000000000000000000002","30000000000000000000000000000003","40000000000000000000000000000004","50000000000000000000000000000005"};
int main(){
 GameSession s;assert(!s.controllerCount());
 assert(s.joinPosition(k[1],2,0)==SessionError::NoSession);
 assert(s.joinPosition(k[0],1,0)==SessionError::Ok);assert(s.host()==1);assert(!s.heroCount());
 assert(s.setPlayers(1,0,s.lobbyRevision(),4)==SessionError::Ok);
 auto gen=s.generation();assert(s.joinPosition(k[3],4,gen)==SessionError::Ok);assert(s.controllerFor(k[3])==4);
 assert(s.joinPosition(k[4],4,gen)==SessionError::Taken);assert(s.controllerCount()==2);
 assert(s.beginCharacters(1,gen,s.lobbyRevision())==SessionError::NotReady);
 assert(s.joinPosition(k[1],2,gen)==SessionError::Ok);assert(s.joinPosition(k[2],3,gen)==SessionError::Ok);
 assert(s.beginCharacters(2,gen,s.lobbyRevision())==SessionError::NotHost);
 assert(s.beginCharacters(1,gen,s.lobbyRevision())==SessionError::Ok);
 auto rev=s.lobbyRevision();assert(s.chooseCharacter(1,gen,rev,1)==SessionError::Ok);
 assert(s.chooseCharacter(2,gen,rev,1)==SessionError::StaleSession);
 assert(s.chooseCharacter(2,gen,s.lobbyRevision(),1)==SessionError::Taken);
 assert(s.chooseCharacter(1,gen,s.lobbyRevision(),2)==SessionError::Full);
 for(uint8_t p=2;p<=4;++p)assert(s.chooseCharacter(p,gen,s.lobbyRevision(),p)==SessionError::Ok);
 assert(s.finalizeParty(1,gen,s.lobbyRevision())==SessionError::NotReady);
 for(uint8_t p=1;p<=4;++p)assert(s.confirmCharacters(p,gen,s.lobbyRevision())==SessionError::Ok);
 assert(s.finalizeParty(2,gen,s.lobbyRevision())==SessionError::NotHost);
 assert(s.finalizeParty(1,gen,s.lobbyRevision())==SessionError::Ok);
 const uint8_t patterns[]={1,3,2,4};
 for(uint8_t id=1;id<=4;++id){auto h=s.hero(id);assert(h->characterId==id&&h->controller==id&&h->pattern==patterns[id-1]);}
 assert(s.beginBinding(1,s.generation(),1)==SessionError::FixedPiece);
 for(uint8_t n=1;n<=4;++n){
  GameSession solo;assert(solo.joinPosition(k[0],1,0)==SessionError::Ok);
  assert(solo.setPlayers(1,0,solo.lobbyRevision(),1)==SessionError::Ok);
  assert(solo.beginCharacters(1,0,solo.lobbyRevision())==SessionError::Ok);
  for(uint8_t c=1;c<=n;++c)assert(solo.chooseCharacter(1,0,solo.lobbyRevision(),c)==SessionError::Ok);
  assert(solo.confirmCharacters(1,0,solo.lobbyRevision())==SessionError::Ok);
  assert(solo.finalizeParty(1,0,solo.lobbyRevision())==SessionError::Ok);assert(solo.heroCount()==n);
  assert(solo.resetParty(1,solo.generation(),solo.lobbyRevision())==SessionError::Ok);assert(!solo.heroCount());assert(solo.controllerFor(k[0])==1);
 }
 GameSession reconnect;assert(reconnect.joinPosition(k[0],1,0)==SessionError::Ok);
 assert(reconnect.setPlayers(1,0,reconnect.lobbyRevision(),2)==SessionError::Ok);
 assert(reconnect.joinPosition(k[1],2,0)==SessionError::Ok);
 auto before=reconnect.lobbyRevision();assert(reconnect.joinPosition(k[1],2,0)==SessionError::Ok);assert(reconnect.lobbyRevision()==before);
 assert(reconnect.leavePosition(2,0,before)==SessionError::Ok);assert(reconnect.controllerCount()==1);assert(!reconnect.controllerFor(k[1]));
 assert(reconnect.joinPosition(k[2],2,0)==SessionError::Ok);
 std::cout<<"Lobby slots, race refusal, per-player choices, host dungeon and fixed patterns passed\n";
}
