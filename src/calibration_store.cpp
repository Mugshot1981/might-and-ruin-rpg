#include "calibration_store.h"
#include "kalibratie.h"
#include <Preferences.h>
#include <cstring>

static_assert(sizeof(int)==4 && sizeof(float)==4 && sizeof(bool)==1,
              "Existing ESP32 calibration layout must be retained.");
static_assert(NUM_TEGELS==rpg::TILE_COUNT,"Tile count differs from board wiring.");
float baseline[NUM_TEGELS][3] = {};
bool baselineGereed = false;
namespace rpg {
static CalibrationData data;
static CalibrationStatus status;
bool loadPhysicalCalibration() {
  data = CalibrationData();
  status = CalibrationStatus();
  baselineGereed = false;
  std::memset(baseline,0,sizeof(baseline));
  Preferences storage;
  if (!storage.begin("hexcal37",true)) {
    status.message="Geen opgeslagen kalibratie gevonden.";
    return false;
  }
  status.version = storage.getUInt("ver",0);
  const uint8_t count = status.version==4 ? 12 : status.version==3 ? 6 : 0;
  const size_t patternBytes = sizeof(int)*count*DIRECTION_COUNT*3;
  const size_t readyBytes = sizeof(bool)*count;
  if (count==0 || storage.getBytesLength("base")!=sizeof(data.baselines) ||
      storage.getBytesLength("pattern")!=patternBytes ||
      storage.getBytesLength("ready")!=readyBytes) {
    storage.end();
    status.message="Kalibratieformaat past niet bij het 37-tegelbord.";
    return false;
  }
  const bool complete =
    storage.getBytes("base",data.baselines,sizeof(data.baselines))==sizeof(data.baselines) &&
    storage.getBytes("pattern",data.patterns,patternBytes)==patternBytes &&
    storage.getBytes("ready",data.ready,readyBytes)==readyBytes;
  data.baselineReady = storage.getBool("baseok",false);
  storage.end();
  if (!complete || !validateCalibration(data)) {
    data = CalibrationData();
    status.message="Opgeslagen kalibratie is onvolledig of ongeldig.";
    return false;
  }
  std::memcpy(baseline,data.baselines,sizeof(baseline));
  baselineGereed = true;
  status.loaded = true;
  for (uint8_t p=0;p<PATTERN_COUNT;++p) if(data.ready[p]) ++status.patterns;
  status.message="Bestaande kalibratie geladen.";
  return true;
}
const CalibrationData& physicalCalibration() { return data; }
const CalibrationStatus& calibrationStatus() { return status; }
}
