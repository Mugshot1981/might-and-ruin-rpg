#pragma once
#include "combat_trial.h"
#include "phone_http.h"
namespace rpg {
class CombatHttp {
 public:
  CombatHttp(WebServer& server,GameSession& game,CombatTrial& trial,TileObservation* board,const char* boot)
    :server_(server),game_(game),trial_(trial),board_(board),boot_(boot) {}
  void registerRoutes();
  void appendState(String& json,JsonFlush flush=nullptr) const;
  bool guardHeroAction(const String& action,uint8_t pattern=0);
  void reply(CombatError error);
 private:
  WebServer& server_;GameSession& game_;CombatTrial& trial_;TileObservation* board_;const char* boot_;
  void action();
};
}
