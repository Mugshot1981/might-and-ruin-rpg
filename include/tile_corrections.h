#pragma once
#include <stdint.h>

namespace rpg {
// Zero-based tile index. Apply once after leesTegelDelta and before recognition.
// T02 is already corrected inside leesTegelDelta and is untouched here.
void corrigeerTegelHerkenning(uint8_t tegelIndex,int delta[3]);
}
