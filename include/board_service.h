#pragma once
#include "bord.h"
#include "physical_core.h"

namespace rpg {
struct BoardColor {uint8_t red=0,green=0,blue=0;};
struct BoardPixelHint {
  uint8_t red=0,green=0,blue=0;
  int8_t facing=-1;
  bool active=false;
  bool individual=false;
  BoardColor leds[6];
};
struct BoardOverlay {BoardPixelHint tiles[TILE_COUNT];bool hideKnown=false;};
void setBoardOverlay(const BoardOverlay* overlay);
void updateBoard(uint32_t now);
const TileObservation& tileObservation(uint8_t index);
bool startLedTest(uint8_t tileNumber,uint32_t now);
}
