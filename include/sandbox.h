#pragma once
#include "combat_profile.h"
#include "room_definition.h"
namespace rpg {
constexpr uint8_t SANDBOX_MAX_DUMMIES=COMBAT_MAX_UNITS-1;
struct SandboxConfig {
 uint8_t heroes=1,count=1;
 uint8_t monsters[SANDBOX_MAX_DUMMIES]={};
 bool enabled[SANDBOX_MAX_DUMMIES]={};
};
struct SandboxRun {
 bool active=false,certain=false,ambiguous=false;uint8_t count=0,bound=0;
 uint8_t monsters[SANDBOX_MAX_DUMMIES]={},patterns[SANDBOX_MAX_DUMMIES]={};
 bool enabled[SANDBOX_MAX_DUMMIES]={};
 MobDefinition profiles[SANDBOX_MAX_DUMMIES]={};
 const MobDefinition* pointers[SANDBOX_MAX_DUMMIES]={};
 char names[SANDBOX_MAX_DUMMIES][56]={};
 void clear(){active=certain=ambiguous=false;count=bound=0;for(auto& p:patterns)p=0;}
};
const RoomDefinition& sandboxVisualRoom();
}
