#pragma once
#include <stdint.h>
namespace rpg {
struct RunInventory {
  // Item ownership stays in CharacterEquipment; these are per-run pickup receipts.
  uint32_t gold=0,sequence=0;
  uint32_t itemSequence=0;
  uint8_t lastItem=0,lastCount=0;
};
}
