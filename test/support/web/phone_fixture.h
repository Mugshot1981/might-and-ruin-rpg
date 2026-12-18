#pragma once
#include "phone_service.h"
#include "audio_test.h"
#include "attack_audio.h"
#include "board_service.h"
#include "calibration_store.h"
#include "kalibratie.h"
#include "sensoren.h"
#include <WiFi.h>
#include <SD.h>
#include <WebServer.h>
#include <cassert>
#include <iostream>
#include <fstream>

FakeSerial Serial;
FakeWiFi WiFi;
extern const uint8_t testCameraJs[] asm("_binary_phone_ui_camera_js_start")="test camera";
extern const uint8_t testPregameJs[] asm("_binary_phone_ui_pregame_js_start")="test pregame";
extern const uint8_t testWorldJs[] asm("_binary_phone_ui_world_layer_js_start")="test world layer";
extern const uint8_t testAppJs[] asm("_binary_phone_ui_app_js_start")="test app";
extern const uint8_t testTrialJs[] asm("_binary_phone_ui_trial_panel_js_start")="test trial js";
extern const uint8_t testTalentsJs[] asm("_binary_phone_ui_talents_js_start")="test talents js";
extern const uint8_t testEquipmentJs[] asm("_binary_phone_ui_equipment_js_start")="test equipment js";
extern const uint8_t testTrialCss[] asm("_binary_phone_ui_trial_panel_css_start")="test trial css";
extern const uint8_t testQuickJs[] asm("_binary_phone_ui_quick_trial_js_start")="test quick trial js";
FakeSD SD;
struct SdFixture {SdFixture(){
  SD.mkdir("/rpg");SD.mkdir("/rpg/images");
  for(const char* path:{"/rpg/images/brakk-01.webp","/rpg/images/stone-02.webp"}){
    const uint8_t bytes[]={1,0,2};auto file=SD.open(path,FILE_WRITE);file.write(bytes,sizeof(bytes));file.close();
  }
}} sdFixture;
extern const uint8_t testClientJs[] asm("_binary_phone_ui_client_identity_js_start")="test client js";
extern const uint8_t testMaintenanceHtml[] asm("_binary_phone_ui_maintenance_html_start")="test maintenance html";
extern const uint8_t testMaintenanceCss[] asm("_binary_phone_ui_maintenance_css_start")="test maintenance css";
extern const uint8_t testMaintenanceJs[] asm("_binary_phone_ui_maintenance_js_start")="test maintenance js";
extern const uint8_t testHtml[] asm("_binary_phone_ui_index_html_start")="test html";
extern const uint8_t testCss[] asm("_binary_phone_ui_board_css_start")="test css";
extern const uint8_t testJs[] asm("_binary_phone_ui_board_js_start")="test board js";
extern const uint8_t testSessionJs[] asm("_binary_phone_ui_session_js_start")="test session js";
extern const uint8_t testCombatJs[] asm("_binary_phone_ui_combat_js_start")="test combat js";
extern const uint8_t testStyleCss[] asm("_binary_phone_ui_style_css_start")="test shared css";
extern const uint8_t testRoomJs[] asm("_binary_phone_ui_room_js_start")="test room js";
extern const uint8_t testUiJs[] asm("_binary_phone_ui_ui_js_start")="test ui js";
extern const uint8_t testFontLicenses[] asm("_binary_phone_ui_assets_font_licenses_txt_start")="test font licenses";
// Real send_P lengths must preserve embedded zero bytes. End aliases share the same object.
#define TEST_BINARY(name,symbol) \
  extern const uint8_t name[] asm("_binary_" symbol "_start")={1,0,2}; \
  asm(".globl _binary_" symbol "_end\n.set _binary_" symbol "_end, _binary_" symbol "_start + 3");
TEST_BINARY(testBrakk,"assets_art_reference_brakk_avatar_01_png")
TEST_BINARY(testStone,"phone_ui_assets_stone_01_webp")
TEST_BINARY(testCinzel,"phone_ui_assets_cinzel_01_ttf_gz")
TEST_BINARY(testAlegreya,"phone_ui_assets_alegreya_regular_01_ttf_gz")
TEST_BINARY(testAlegreyaBold,"phone_ui_assets_alegreya_bold_01_ttf_gz")
#undef TEST_BINARY
float baseline[NUM_TEGELS][3]={};
bool baselineGereed=true;
static rpg::TileObservation tiles[NUM_TEGELS];
static int ledCalls=0,audioCalls=0,skillAudioCalls=0,skillPreparationCalls[15]={},mendingHeartbeats=0;
extern "C" void esp_fill_random(void* destination,size_t length) {
  static uint8_t seed=1;auto* bytes=static_cast<uint8_t*>(destination);
  for(size_t i=0;i<length;++i)bytes[i]=seed++;
}
bool sensorenActueel() {return true;}
void leesZoneHerstartInfo(byte,ZoneHerstartInfo& info) {info.online=true;}
namespace rpg {
static BoardOverlay lastOverlay;
void setBoardOverlay(const BoardOverlay* value) {lastOverlay=value?*value:BoardOverlay();}
const TileObservation& tileObservation(uint8_t tile) {return tiles[tile];}
const CalibrationStatus& calibrationStatus() {
  static CalibrationStatus status;status.loaded=true;status.patterns=12;status.version=4;
  status.message="Bestaande kalibratie geladen.";return status;
}
bool startLedTest(uint8_t tile,uint32_t) {++ledCalls;return tile>=1 && tile<=37;}
bool audioTestReady() {return true;}
bool audioTestBusy() {return false;}
bool startAudioTest() {++audioCalls;return true;}
bool startSkillSound(uint8_t skill,uint8_t quality,uint8_t preparationVariant){++skillAudioCalls;if(!quality&&skill<15)++skillPreparationCalls[skill];if(skill==13&&!quality&&preparationVariant==1)++mendingHeartbeats;return true;}
static bool lastAttackWasBreach=false,lastAttackWasFaultline=false;
bool startAttackSound(bool faultline,uint8_t,uint8_t,bool breach){++skillAudioCalls;lastAttackWasFaultline=faultline;lastAttackWasBreach=breach;return true;}
uint8_t loadAttackSounds(){return 6;}
uint8_t attackSoundCount(){return 6;}
void updateAttackAudio(){}
static bool fakeNarrationAvailable=false;static uint32_t fakeNarrationStart=0;static uint8_t fakeNarrationCue=0;static uint32_t fakeNarrationFrames[4]={22050,22050,22050,22050};
const AttackClip* narrationClip(uint8_t cue){static AttackClip clips[4];if(!fakeNarrationAvailable||cue<1||cue>4)return nullptr;clips[cue-1].frames=fakeNarrationFrames[cue-1];return &clips[cue-1];}
const AttackClip* battleMusicClip(){return nullptr;}
const AttackClip* insectClip(uint8_t){return nullptr;}
bool startNarrationSound(uint8_t cue){if(!narrationClip(cue))return false;fakeNarrationCue=cue;fakeNarrationStart=millis();return true;}
bool narrationSoundPlaying(){return fakeNarrationCue&&uint32_t(millis()-fakeNarrationStart)<fakeNarrationFrames[fakeNarrationCue-1]*1000/22050;}
uint32_t narrationSoundPositionMs(){return fakeNarrationCue?std::min<uint32_t>(fakeNarrationFrames[fakeNarrationCue-1]*1000/22050,millis()-fakeNarrationStart):0;}
void stopNarrationSound(){fakeNarrationCue=0;}
bool startInsectAttackSound(uint8_t variant,uint8_t quality){return startAttackSound(false,variant,quality,false);}
uint8_t lastInsectSound(){return 0;}
void updateEffectSequences(){}
static AudioVolumes fakeVolumes;
static bool fakeAmbience=false,fakeBattleMusic=false;
const AttackClip* ambienceClip(){static AttackClip clip;return &clip;}
void updateAmbiencePlayback(bool wanted,bool battle){fakeAmbience=wanted;fakeBattleMusic=battle;}
bool audioAmbiencePlaying(){return fakeAmbience;}
AudioVolumes audioVolumes(){return fakeVolumes;}
bool setAudioVolumes(uint8_t bg,uint8_t fx,uint32_t revision){if(bg>100||fx>100||revision!=fakeVolumes.revision)return false;if(bg!=fakeVolumes.ambience||fx!=fakeVolumes.effects){fakeVolumes.ambience=bg;fakeVolumes.effects=fx;++fakeVolumes.revision;}return true;}
uint32_t ambienceLoopCount(){return 0;}
uint32_t audioReadErrors(){return 0;}
uint32_t audioUnderruns(){return 0;}
}
using Args=std::map<std::string,std::string>;
static WebServer::Response call(HTTPMethod method,const char* path,const Args& args={},
                               const char* key="",bool marker=true) {
  Args headers={{"x-rpg-client",key}};
  if(marker)headers["x-rpg-request"]="1";
  auto* server=WebServer::instance();server->queue(method,path,args,headers);
  rpg::updatePhoneService();return server->response();
}
static std::string field(const std::string& body,const char* name) {
  const std::string start=std::string("\"")+name+"\":\"";
  const size_t p=body.find(start);assert(p!=std::string::npos);
  const size_t first=p+start.size();return body.substr(first,body.find('"',first)-first);
}
static const char* keys[]={
  "10000000000000000000000000000001","20000000000000000000000000000002",
  "30000000000000000000000000000003","40000000000000000000000000000004",
  "50000000000000000000000000000005"
};
