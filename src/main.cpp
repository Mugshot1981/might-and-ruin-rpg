#include <Arduino.h>
#include "audio_test.h"
#include "board_service.h"
#include "calibration_store.h"
#include "leduitvoer37.h"
#include "phone_service.h"
#include "sensoren.h"

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("MIGHT AND RUIN RPG | BOARD BASIS 01");
  rpg::loadPhysicalCalibration();
  Serial.println(rpg::calibrationStatus().message);
  initialiseerSensoren();
  initialiseerLedUitvoer37();
  Serial.println(rpg::initializeAudioTest() ? "RPG | AUDIO=OK" : "RPG | AUDIO=FOUT");
  Serial.println(rpg::startPhoneService() ? "RPG | WIFI=OK" : "RPG | WIFI=FOUT");
}

void loop() {
  verwerkSensoren();
  rpg::updateBoard(millis());
  rpg::updatePhoneService();
  delay(5);
}
