#pragma once
#include <stdint.h>

namespace rpg {
constexpr uint8_t TILE_COUNT = 37;
constexpr uint8_t PATTERN_COUNT = 12;
constexpr uint8_t DIRECTION_COUNT = 6;
constexpr uint32_t SETTLE_MS = 500;

struct CalibrationData {
  float baselines[TILE_COUNT][3] = {};
  int patterns[PATTERN_COUNT][DIRECTION_COUNT][3] = {};
  bool ready[PATTERN_COUNT] = {};
  bool baselineReady = false;
};

enum class MatchKind : uint8_t { Empty, Known, Uncertain };
enum class Quality : uint8_t { None, Red, Orange, Green };
struct PatternMatch {
  MatchKind kind = MatchKind::Empty;
  uint8_t patternId = 0;
  int8_t facing = -1;
  Quality quality = Quality::None;
  float distance = 0;
  float margin = 0;
};

PatternMatch matchPattern(const int delta[3], const CalibrationData& calibration);
bool validateCalibration(const CalibrationData& calibration);

struct TileObservation {
  PatternMatch match;
  bool fresh = false;
  bool calibrationReady = false;
  bool settling = false;
  bool observed = false;
};

class TileTracker {
 public:
  void update(const int delta[3], bool fresh, bool calibrationReady,
              uint32_t now, const CalibrationData& calibration);
  const TileObservation& observation() const { return observation_; }
 private:
  TileObservation observation_;
  int reference_[3] = {};
  uint32_t stableSince_ = 0;
  bool referenceSet_ = false;
};
}
