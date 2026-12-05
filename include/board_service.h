#pragma once
#include "bord.h"
#include "physical_core.h"

namespace rpg {
void updateBoard(uint32_t now);
const TileObservation& tileObservation(uint8_t index);
bool startLedTest(uint8_t tileNumber,uint32_t now);
}
