#include "board_service.h"
#include "calibration_store.h"
#include "kalibratie.h"
#include "sensoren.h"
#include "tile_corrections.h"
#include "leduitvoer37.h"
#include <FastLED.h>

namespace rpg {
namespace {
TileTracker trackers[TILE_COUNT];
CRGB pixels[TILE_COUNT*6];
BoardOverlay boardOverlay;
uint32_t lastFrame = 0, testStarted = 0;
uint8_t testTile = 0;
const uint8_t ledForDirection[6] = {0,5,4,3,2,1};

void drawTile(uint8_t index,const CRGB& color,int facing) {
  const int first = tegels[index].eersteLed;
  for(uint8_t i=0;i<6;++i) pixels[first+i]=color;
  if(facing>=0 && facing<6) pixels[first+ledForDirection[facing]]=CRGB::White;
}
}

const TileObservation& tileObservation(uint8_t index) {
  return trackers[index].observation();
}
void setBoardOverlay(const BoardOverlay* overlay) {boardOverlay=overlay ? *overlay : BoardOverlay();}

bool startLedTest(uint8_t tileNumber,uint32_t now) {
  if(tileNumber<1 || tileNumber>TILE_COUNT) return false;
  testTile=tileNumber; testStarted=now; return true;
}

void updateBoard(uint32_t now) {
  const CalibrationData& calibration=physicalCalibration();
  for(uint8_t t=0;t<TILE_COUNT;++t) {
    int delta[3] = {};
    const bool fresh=sensorMetingActueel(t);
    if(fresh && baselineGereed) {
      leesTegelDelta(t,delta);
      corrigeerTegelHerkenning(t,delta);
    }
    trackers[t].update(delta,fresh,baselineGereed,now,calibration);
  }
  if(uint32_t(now-lastFrame)<50) return;
  lastFrame=now;
  fill_solid(pixels,TILE_COUNT*6,CRGB::Black);
  for(uint8_t t=0;t<TILE_COUNT;++t) {
    const TileObservation& state=tileObservation(t);
    if(!state.fresh || !state.calibrationReady) continue;
    if(state.settling) drawTile(t,CRGB(100,50,0),-1);
    else if(state.match.kind==MatchKind::Known && !boardOverlay.hideKnown)
      drawTile(t,CRGB(0,40,90),state.match.facing);
    else if(state.match.kind==MatchKind::Uncertain) drawTile(t,CRGB(110,25,0),-1);
  }
  if(testTile && uint32_t(now-testStarted)>=1500) testTile=0;
  if(testTile) {
    const TileObservation& state=tileObservation(testTile-1);
    const int facing=state.fresh && state.calibrationReady && !state.settling &&
      state.match.kind==MatchKind::Known ? state.match.facing : 0;
    drawTile(testTile-1,CRGB(0,90,120),facing);
  }
  for(uint8_t t=0;t<TILE_COUNT;++t) {
    const auto& hint=boardOverlay.tiles[t];
    if(hint.active){
      if(hint.individual){const int first=tegels[t].eersteLed;for(int i=0;i<6;++i)pixels[first+i]=CRGB(hint.leds[i].red,hint.leds[i].green,hint.leds[i].blue);}
      else drawTile(t,CRGB(hint.red,hint.green,hint.blue),hint.facing);
    }
  }
  verstuurLedUitvoer37(pixels,100);
}
}
