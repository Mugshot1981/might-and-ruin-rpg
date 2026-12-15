#include "game_session.h"
#include <cstring>

namespace rpg {
namespace {
bool validKey(const char* value) {
  if(!value || std::strlen(value)!=32) return false;
  bool nonzero=false;
  for(uint8_t i=0;i<32;++i) {
    const char c=value[i];
    if(!((c>='0' && c<='9') || (c>='a' && c<='f'))) return false;
    nonzero=nonzero || c!='0';
  }
  return nonzero;
}
bool known(const TileObservation& tile) {
  return knownPiece(tile);
}
bool doubtful(const TileObservation& tile,uint8_t pattern) {
  return tile.observed && tile.match.kind==MatchKind::Known &&
    tile.match.patternId==pattern && !known(tile);
}
}

uint8_t GameSession::controllerFor(const char* key) const {
  if(!validKey(key)) return 0;
  for(uint8_t i=0;i<MAX_CONTROLLERS;++i)
    if(std::strcmp(keys_[i],key)==0) return i+1;
  return 0;
}
SessionError GameSession::join(const char* key,uint8_t& controller) {
  controller=0;
  if(managed_)return SessionError::NotReady;
  if(!validKey(key)) return SessionError::InvalidClient;
  controller=controllerFor(key);
  if(controller) return SessionError::Ok;
  if(controllers_==MAX_CONTROLLERS) return SessionError::Full;
  std::memcpy(keys_[controllers_],key,33);
  controller=++controllers_;
  return SessionError::Ok;
}
const SessionHero* GameSession::hero(uint8_t id) const {
  return id>=1 && id<=count_ ? &heroes_[id-1] : nullptr;
}
SessionError GameSession::check(uint8_t controller,uint32_t generation) const {
  if(!occupied(controller)) return SessionError::UnknownController;
  if(count_==0) return SessionError::NoSession;
  if(generation!=generation_) return SessionError::StaleSession;
  return SessionError::Ok;
}
SessionError GameSession::owned(uint8_t controller,uint32_t generation,uint8_t id) const {
  const SessionError error=check(controller,generation);
  if(error!=SessionError::Ok) return error;
  const SessionHero* h=hero(id);
  if(!h) return SessionError::InvalidHero;
  return h->controller==controller ? SessionError::Ok : SessionError::NotOwner;
}
SessionError GameSession::create(uint8_t controller,uint32_t generation,uint8_t count) {
  if(!occupied(controller)) return SessionError::UnknownController;
  if(count<1 || count>MAX_HEROES) return SessionError::InvalidCount;
  if(generation!=generation_) return SessionError::StaleSession;
  if((count_ || managed_) && host_!=controller) return SessionError::NotHost;
  ++generation_;if(!generation_) ++generation_;
  count_=count;host_=controller;bindingHero_=bindingController_=0;
  for(uint8_t i=0;i<MAX_HEROES;++i) {
    heroes_[i]=SessionHero();
    if(i<count_) {heroes_[i].id=i+1;heroes_[i].characterId=i+1;}
  }
  return SessionError::Ok;
}
SessionError GameSession::createParty(uint8_t controller,uint32_t generation,uint8_t count,
                                     const uint8_t* characters,const uint8_t* owners) {
  if(count<1 || count>MAX_HEROES)return SessionError::InvalidCount;
  if(!characters || !owners)return SessionError::InvalidHero;
  uint8_t used=0;
  for(uint8_t i=0;i<count;++i) {
    if(characters[i]<1 || characters[i]>4 || (used & (1u<<characters[i])))return SessionError::InvalidHero;
    used|=uint8_t(1u<<characters[i]);
    if(!occupied(owners[i]))return SessionError::UnknownController;
  }
  const auto error=create(controller,generation,count);if(error!=SessionError::Ok)return error;
  for(uint8_t i=0;i<count;++i) {heroes_[i].characterId=characters[i];heroes_[i].controller=owners[i];}
  return SessionError::Ok;
}
SessionError GameSession::createFixedParty(uint8_t controller,uint32_t generation,uint8_t count,const uint8_t* characters,const uint8_t* owners){
  const auto error=createParty(controller,generation,count,characters,owners);if(error!=SessionError::Ok)return error;
  const uint8_t patterns[4]={1,3,2,4};managed_=true;playerLimit_=controllers_;lobbyStage_=3;
  for(uint8_t i=0;i<count_;++i){heroes_[i].pattern=patterns[heroes_[i].characterId-1];heroes_[i].presence=HeroPresence::Missing;}
  bumpLobby();return SessionError::Ok;
}
SessionError GameSession::claim(uint8_t controller,uint32_t generation,uint8_t id) {
  const SessionError error=check(controller,generation);
  if(error!=SessionError::Ok) return error;
  if(!hero(id)) return SessionError::InvalidHero;
  SessionHero& h=heroes_[id-1];
  if(h.controller && h.controller!=controller) return SessionError::Taken;
  h.controller=controller;
  return SessionError::Ok;
}
SessionError GameSession::release(uint8_t controller,uint32_t generation,uint8_t id) {
  const SessionError error=owned(controller,generation,id);
  if(error!=SessionError::Ok) return error;
  heroes_[id-1].controller=0;
  if(bindingHero_==id) bindingHero_=bindingController_=0;
  return SessionError::Ok;
}
SessionError GameSession::beginBinding(uint8_t controller,uint32_t generation,uint8_t id) {
  const SessionError error=owned(controller,generation,id);
  if(error!=SessionError::Ok) return error;
  if(managed_)return SessionError::FixedPiece;
  if(bindingHero_ && (bindingHero_!=id || bindingController_!=controller)) return SessionError::BindingBusy;
  bindingHero_=id;bindingController_=controller;
  return SessionError::Ok;
}
SessionError GameSession::cancelBinding(uint8_t controller,uint32_t generation,uint8_t id) {
  const SessionError error=check(controller,generation);
  if(error!=SessionError::Ok) return error;
  if(!bindingHero_ || bindingHero_!=id) return SessionError::NoBinding;
  if(controller!=bindingController_ && controller!=host_) return SessionError::NotOwner;
  bindingHero_=bindingController_=0;
  return SessionError::Ok;
}
SessionError GameSession::confirmBinding(uint8_t controller,uint32_t generation,uint8_t id,
                                       uint8_t tile,uint8_t expectedPattern,
                                       const TileObservation board[TILE_COUNT]) {
  const SessionError error=owned(controller,generation,id);
  if(error!=SessionError::Ok) return error;
  if(managed_)return SessionError::FixedPiece;
  if(bindingHero_!=id || bindingController_!=controller) return SessionError::NoBinding;
  if(tile>=TILE_COUNT) return SessionError::InvalidTile;
  if(!board || !known(board[tile]) || board[tile].match.patternId!=expectedPattern)
    return SessionError::NotRecognized;
  for(uint8_t i=0;i<count_;++i)
    if(heroes_[i].id!=id && heroes_[i].pattern==expectedPattern) return SessionError::PatternInUse;
  uint8_t matches=0;
  for(uint8_t t=0;t<TILE_COUNT;++t) {
    if(doubtful(board[t],expectedPattern)) return SessionError::NotRecognized;
    if(known(board[t]) && board[t].match.patternId==expectedPattern) ++matches;
  }
  if(matches!=1) return SessionError::DuplicatePattern;
  heroes_[id-1].pattern=expectedPattern;
  bindingHero_=bindingController_=0;
  observe(board);
  return SessionError::Ok;
}
SessionError GameSession::unbind(uint8_t controller,uint32_t generation,uint8_t id) {
  const SessionError error=owned(controller,generation,id);
  if(error!=SessionError::Ok) return error;
  if(managed_)return SessionError::FixedPiece;
  SessionHero& h=heroes_[id-1];
  h.pattern=0;h.tile=h.facing=h.lastTile=h.lastFacing=-1;h.presence=HeroPresence::Unbound;
  if(bindingHero_==id) bindingHero_=bindingController_=0;
  return SessionError::Ok;
}
void GameSession::observe(const TileObservation board[TILE_COUNT]) {
  for(uint8_t i=0;i<count_;++i) {
    SessionHero& h=heroes_[i];
    const auto sight=locatePiece(board,h.pattern);
    h.presence=sight.presence;h.tile=sight.tile;h.facing=sight.facing;
    if(h.presence==HeroPresence::Present) {h.lastTile=h.tile;h.lastFacing=h.facing;}
  }
}
void GameSession::bumpLobby(){if(!++lobbyRevision_)++lobbyRevision_;}
SessionError GameSession::lobbyCheck(uint8_t p,uint32_t g,uint32_t r) const {
  if(!managed_ || !occupied(p))return SessionError::UnknownController;
  if(g!=generation_ || r!=lobbyRevision_)return SessionError::StaleSession;
  return SessionError::Ok;
}
SessionError GameSession::joinPosition(const char* key,uint8_t p,uint32_t g){
  if(!validKey(key) || p<1 || p>4)return SessionError::InvalidClient;
  if(g!=generation_)return SessionError::StaleSession;
  const uint8_t previous=controllerFor(key);
  if(previous)return previous==p ? SessionError::Ok : SessionError::Taken;
  if(occupied(p))return SessionError::Taken;
  if(count_)return SessionError::NotReady;
  if(p!=1 && (!managed_ || !occupied(1) || p>playerLimit_))return SessionError::NoSession;
  if(managed_ && lobbyStage_!=0)return SessionError::NotReady;
  if(!managed_ && controllers_)return SessionError::NotReady;
  managed_=true;host_=1;std::memcpy(keys_[p-1],key,33);++controllers_;bumpLobby();
  return SessionError::Ok;
}
SessionError GameSession::setPlayers(uint8_t p,uint32_t g,uint32_t r,uint8_t count){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(p!=1)return SessionError::NotHost;
  if(lobbyStage_!=0 || count_)return SessionError::NotReady;
  if(count<1 || count>4)return SessionError::InvalidCount;
  for(uint8_t i=count+1;i<=4;++i)if(occupied(i))return SessionError::Taken;
  playerLimit_=count;bumpLobby();return SessionError::Ok;
}
SessionError GameSession::beginCharacters(uint8_t p,uint32_t g,uint32_t r){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(p!=1)return SessionError::NotHost;
  if(lobbyStage_!=0 || !playerLimit_ || controllers_!=playerLimit_)return SessionError::NotReady;
  for(uint8_t i=1;i<=playerLimit_;++i)if(!occupied(i))return SessionError::NotReady;
  lobbyStage_=1;bumpLobby();return SessionError::Ok;
}
SessionError GameSession::chooseCharacter(uint8_t p,uint32_t g,uint32_t r,uint8_t character){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(lobbyStage_!=1 || confirmed(p))return SessionError::NotReady;
  if(character<1 || character>4)return SessionError::InvalidHero;
  auto& owner=characterOwners_[character-1];
  if(owner && owner!=p)return SessionError::Taken;
  if(!owner){
    uint8_t free=0,empty=0;
    for(auto o:characterOwners_)if(!o)++free;
    for(uint8_t i=1;i<=playerLimit_;++i){bool has=false;for(auto o:characterOwners_)has=has||o==i;if(!has)++empty;}
    bool mine=false;for(auto o:characterOwners_)mine=mine||o==p;
    if(mine && free<=empty)return SessionError::Full;
  }
  owner=owner ? 0 : p;bumpLobby();return SessionError::Ok;
}
SessionError GameSession::confirmCharacters(uint8_t p,uint32_t g,uint32_t r){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(lobbyStage_!=1)return SessionError::NotReady;
  bool mine=false;for(auto o:characterOwners_)mine=mine||o==p;
  if(!mine)return SessionError::InvalidHero;
  confirmed_[p-1]=true;bool all=true;
  for(uint8_t i=1;i<=playerLimit_;++i)all=all&&confirmed(i);
  if(all)lobbyStage_=2;
  bumpLobby();return SessionError::Ok;
}
SessionError GameSession::editCharacters(uint8_t p,uint32_t g,uint32_t r){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(lobbyStage_!=1 && lobbyStage_!=2)return SessionError::NotReady;
  confirmed_[p-1]=false;lobbyStage_=1;bumpLobby();return SessionError::Ok;
}
SessionError GameSession::finalizeParty(uint8_t p,uint32_t g,uint32_t r){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(p!=1)return SessionError::NotHost;
  if(lobbyStage_!=2)return SessionError::NotReady;
  uint8_t chars[4]={},owners[4]={},n=0;
  for(uint8_t i=1;i<=playerLimit_;++i)if(!occupied(i)||!confirmed(i))return SessionError::NotReady;
  for(uint8_t i=1;i<=4;++i)if(characterOwner(i)){chars[n]=i;owners[n++]=characterOwner(i);}
  e=createParty(p,g,n,chars,owners);if(e!=SessionError::Ok)return e;
  // NVS UnitType numbering, wargame units.h at bbfde471: Warrior1, Shaman3, Archer2, Berserker4.
  const uint8_t patterns[4]={1,3,2,4};
  for(uint8_t i=0;i<count_;++i){heroes_[i].pattern=patterns[heroes_[i].characterId-1];heroes_[i].presence=HeroPresence::Missing;}
  lobbyStage_=3;bumpLobby();return SessionError::Ok;
}
SessionError GameSession::leavePosition(uint8_t p,uint32_t g,uint32_t r){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(count_ || (p==1 && controllers_>1))return SessionError::NotReady;
  keys_[p-1][0]=0;--controllers_;
  for(auto& o:characterOwners_)if(o==p)o=0;
  for(auto& ready:confirmed_)ready=false;
  lobbyStage_=0;
  if(p==1){host_=0;managed_=false;playerLimit_=0;}
  bumpLobby();return SessionError::Ok;
}
SessionError GameSession::resetParty(uint8_t p,uint32_t g,uint32_t r){
  auto e=lobbyCheck(p,g,r);if(e!=SessionError::Ok)return e;
  if(p!=1)return SessionError::NotHost;
  for(auto& h:heroes_)h=SessionHero();
  for(auto& o:characterOwners_)o=0;
  for(auto& ready:confirmed_)ready=false;
  count_=0;bindingHero_=bindingController_=0;lobbyStage_=0;
  if(!++generation_)++generation_;
  bumpLobby();return SessionError::Ok;
}

}
