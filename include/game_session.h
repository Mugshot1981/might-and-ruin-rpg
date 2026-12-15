#pragma once
#include "physical_core.h"
#include "piece_binding.h"
#include <stdint.h>

namespace rpg {
constexpr uint8_t MAX_CONTROLLERS=4;
constexpr uint8_t MAX_HEROES=4;

enum class SessionError : uint8_t {
  Ok, InvalidClient, Full, UnknownController, InvalidCount, NoSession,
  StaleSession, NotHost, InvalidHero, Taken, NotOwner, BindingBusy,
  NoBinding, InvalidTile, NotRecognized, PatternInUse, DuplicatePattern, NotReady, FixedPiece
};
using HeroPresence=PiecePresence;

struct SessionHero {
  uint8_t id=0;
  uint8_t characterId=0;
  uint8_t controller=0;
  uint8_t pattern=0;
  int8_t tile=-1;
  int8_t facing=-1;
  int8_t lastTile=-1;
  int8_t lastFacing=-1;
  HeroPresence presence=HeroPresence::Unbound;
};

class GameSession {
 public:
  SessionError join(const char* clientKey,uint8_t& controller);
  SessionError joinPosition(const char* key,uint8_t position,uint32_t generation);
  bool occupied(uint8_t position) const {return position>=1 && position<=4 && keys_[position-1][0];}
  bool fixedHeroes() const {return managed_;}
  uint8_t playerLimit() const {return playerLimit_;}
  uint8_t lobbyStage() const {return lobbyStage_;} // 0=players,1=characters,2=dungeon,3=board
  uint32_t lobbyRevision() const {return lobbyRevision_;}
  uint8_t characterOwner(uint8_t id) const {return id>=1 && id<=4 ? characterOwners_[id-1] : 0;}
  bool confirmed(uint8_t player) const {return player>=1 && player<=4 && confirmed_[player-1];}
  SessionError setPlayers(uint8_t player,uint32_t generation,uint32_t revision,uint8_t count);
  SessionError beginCharacters(uint8_t player,uint32_t generation,uint32_t revision);
  SessionError chooseCharacter(uint8_t player,uint32_t generation,uint32_t revision,uint8_t character);
  SessionError confirmCharacters(uint8_t player,uint32_t generation,uint32_t revision);
  SessionError editCharacters(uint8_t player,uint32_t generation,uint32_t revision);
  SessionError finalizeParty(uint8_t player,uint32_t generation,uint32_t revision);
  SessionError leavePosition(uint8_t player,uint32_t generation,uint32_t revision);
  SessionError resetParty(uint8_t player,uint32_t generation,uint32_t revision);
  uint8_t controllerFor(const char* clientKey) const;
  uint8_t controllerCount() const { return controllers_; }
  uint8_t heroCount() const { return count_; }
  uint8_t host() const { return host_; }
  uint32_t generation() const { return generation_; }
  uint8_t bindingHero() const { return bindingHero_; }
  uint8_t bindingController() const { return bindingController_; }
  const SessionHero* hero(uint8_t id) const;

  SessionError create(uint8_t controller,uint32_t generation,uint8_t count);
  SessionError createFixedParty(uint8_t controller,uint32_t generation,uint8_t count,const uint8_t* characters,const uint8_t* owners);
  SessionError createParty(uint8_t controller,uint32_t generation,uint8_t count,
                           const uint8_t* characters,const uint8_t* owners);
  SessionError claim(uint8_t controller,uint32_t generation,uint8_t hero);
  SessionError release(uint8_t controller,uint32_t generation,uint8_t hero);
  SessionError beginBinding(uint8_t controller,uint32_t generation,uint8_t hero);
  SessionError cancelBinding(uint8_t controller,uint32_t generation,uint8_t hero);
  SessionError confirmBinding(uint8_t controller,uint32_t generation,uint8_t hero,
                             uint8_t tile,uint8_t expectedPattern,
                             const TileObservation board[TILE_COUNT]);
  SessionError unbind(uint8_t controller,uint32_t generation,uint8_t hero);
  void observe(const TileObservation board[TILE_COUNT]);

 private:
  bool managed_=false;
  uint8_t playerLimit_=0,lobbyStage_=0,characterOwners_[4]={};
  bool confirmed_[4]={};
  uint32_t lobbyRevision_=1;
  SessionError lobbyCheck(uint8_t player,uint32_t generation,uint32_t revision) const;
  void bumpLobby();
  char keys_[MAX_CONTROLLERS][33] = {};
  uint8_t controllers_=0,count_=0,host_=0,bindingHero_=0,bindingController_=0;
  uint32_t generation_=0;
  SessionHero heroes_[MAX_HEROES];
  SessionError check(uint8_t controller,uint32_t generation) const;
  SessionError owned(uint8_t controller,uint32_t generation,uint8_t hero) const;
};
}
