#include "phone_service.h"
#include "audio_test.h"
#include "board_service.h"
#include "calibration_store.h"
#include "kalibratie.h"
#include "sensoren.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <stdlib.h>

extern const uint8_t rpgHtml[] asm("_binary_phone_ui_index_html_start");
extern const uint8_t rpgCss[] asm("_binary_phone_ui_board_css_start");
extern const uint8_t rpgJs[] asm("_binary_phone_ui_board_js_start");

namespace rpg {
namespace {
WebServer server(80);
const char* jsonBool(bool value) { return value ? "true" : "false"; }
void noCache() { server.sendHeader("Cache-Control","no-store"); }
void reply(int status,const char* text) {
  noCache(); server.send(status,"application/json; charset=utf-8",text);
}
const char* observationStatus(const TileObservation& o) {
  if(!o.fresh) return "offline";
  if(!o.calibrationReady) return "calibration-needed";
  if(o.settling || !o.observed) return "settling";
  if(o.match.kind==MatchKind::Known) return "known";
  if(o.match.kind==MatchKind::Uncertain) return "uncertain";
  return "empty";
}
void sendState() {
  const CalibrationStatus& calibration=calibrationStatus();
  String json;
  json.reserve(8000);
  json="{\"application\":\"might-and-ruin-rpg\",\"milestone\":\"board-basis-01\",\"schemaVersion\":1";
  json+=",\"uptime\":"; json+=String(millis());
  json+=",\"sensorDataReady\":"; json+=jsonBool(sensorenActueel());
  json+=",\"calibration\":{\"loaded\":"; json+=jsonBool(calibration.loaded);
  json+=",\"baselineReady\":"; json+=jsonBool(baselineGereed);
  json+=",\"version\":"; json+=String(calibration.version);
  json+=",\"patterns\":"; json+=String(calibration.patterns);
  json+=",\"message\":\""; json+=calibration.message; json+="\"}";
  json+=",\"audio\":{\"ready\":"; json+=jsonBool(audioTestReady());
  json+=",\"busy\":"; json+=jsonBool(audioTestBusy()); json+="}";
  json+=",\"zones\":[";
  for(byte z=1;z<=7;++z) {
    if(z>1) json+=',';
    ZoneHerstartInfo info; leesZoneHerstartInfo(z,info);
    json+="{\"id\":"; json+=String(z); json+=",\"online\":";
    json+=jsonBool(info.online); json+='}';
  }
  json+="],\"tiles\":[";
  for(byte t=0;t<TILE_COUNT;++t) {
    if(t) json+=',';
    const TileObservation& o=tileObservation(t);
    json+="{\"id\":"; json+=String(t+1);
    json+=",\"x\":"; json+=String(bordX[t]);
    json+=",\"y\":"; json+=String(bordY[t]);
    json+=",\"fresh\":"; json+=jsonBool(o.fresh);
    json+=",\"status\":\""; json+=observationStatus(o); json+='"';
    json+=",\"patternId\":";
    const bool known=o.observed && o.match.kind==MatchKind::Known;
    json+=known ? String(o.match.patternId) : String("null");
    json+=",\"facing\":";
    json+=known ? String(static_cast<int>(o.match.facing)) : String("null");
    json+=",\"quality\":"; json+=String(static_cast<uint8_t>(o.match.quality));
    json+='}';
  }
  json+="]}";
  noCache(); server.send(200,"application/json; charset=utf-8",json);
}
}

bool startPhoneService() {
  WiFi.mode(WIFI_AP);
  if(!WiFi.softAP("MIGHT_RUIN_RPG","RuinBoard37",1,false,4)) return false;
  server.on("/",HTTP_GET,[]{noCache();server.send_P(200,"text/html; charset=utf-8",reinterpret_cast<const char*>(rpgHtml));});
  server.on("/board.css",HTTP_GET,[]{noCache();server.send_P(200,"text/css; charset=utf-8",reinterpret_cast<const char*>(rpgCss));});
  server.on("/board.js",HTTP_GET,[]{noCache();server.send_P(200,"application/javascript; charset=utf-8",reinterpret_cast<const char*>(rpgJs));});
  server.on("/api/state",HTTP_GET,sendState);
  server.on("/api/led-test",HTTP_POST,[]{
    const String value=server.arg("tile");
    char* end=nullptr;
    const long tile=strtol(value.c_str(),&end,10);
    if(value.length()==0 || end==value.c_str() || *end!='\0' || tile<1 || tile>TILE_COUNT) {
      reply(400,"{\"ok\":false,\"error\":\"Kies een tegel van 1 tot 37.\"}"); return;
    }
    startLedTest(static_cast<uint8_t>(tile),millis());
    reply(200,"{\"ok\":true}");
  });
  server.on("/api/audio-test",HTTP_POST,[]{
    if(!audioTestReady()) {reply(503,"{\"ok\":false,\"error\":\"Geluid niet beschikbaar.\"}");return;}
    if(!startAudioTest()) {reply(409,"{\"ok\":false,\"error\":\"Geluidstest is al bezig of kon niet starten.\"}");return;}
    reply(202,"{\"ok\":true}");
  });
  server.onNotFound([]{reply(404,"{\"ok\":false,\"error\":\"Niet gevonden.\"}");});
  server.begin();
  Serial.print("RPG | Open http://"); Serial.println(WiFi.softAPIP());
  return true;
}
void updatePhoneService() {server.handleClient();}
}
