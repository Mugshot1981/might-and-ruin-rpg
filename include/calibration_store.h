#pragma once
#include "physical_core.h"

namespace rpg {
struct CalibrationStatus {
  bool loaded = false;
  uint32_t version = 0;
  uint8_t patterns = 0;
  const char* message = "Kalibratie nog niet geladen.";
};
bool loadPhysicalCalibration();
const CalibrationData& physicalCalibration();
const CalibrationStatus& calibrationStatus();
}
