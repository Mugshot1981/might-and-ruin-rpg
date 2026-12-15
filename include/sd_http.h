#pragma once
#include "combat_trial.h"
#include "phone_http.h"
#include "sd_service.h"
namespace rpg {
class SdHttp {
 public:
  SdHttp(WebServer& server,GameSession& game,CombatTrial& trial,const char* boot)
    :server_(server),game_(game),trial_(trial),boot_(boot){}
  void registerRoutes();
  void appendState(String& json) const;
  bool serveFile(const char* alias=nullptr);
 private:
  WebServer& server_;GameSession& game_;CombatTrial& trial_;const char* boot_;
  uint8_t bytes_[SD_CHUNK_BYTES];
  bool allowed();
  void list();void makeDirectory();void upload();void reply(SdError error);
};
// Strict bounded decoder; rejects incomplete padding and noncanonical trailing bits.
bool sdDecodeBase64(const char* text,uint8_t* output,size_t capacity,size_t& length);
}
