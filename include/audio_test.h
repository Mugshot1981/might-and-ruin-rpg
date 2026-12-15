#pragma once
#include <stdint.h>
#include "audio_mixer.h"
namespace rpg {
bool initializeAudioTest();
bool audioTestReady();
bool audioTestBusy();
bool startAudioTest();
bool startSkillSound(uint8_t skill,uint8_t quality);
bool startAttackSound(bool faultline,uint8_t variant,uint8_t quality,bool breach=false);
void updateAmbiencePlayback(bool wanted);
bool audioAmbiencePlaying();
bool audioStreamInUse(uint8_t slot);
AudioVolumes audioVolumes();
bool setAudioVolumes(uint8_t ambience,uint8_t effects,uint32_t revision);
uint32_t audioUnderruns();
}
