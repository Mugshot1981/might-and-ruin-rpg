#include "physical_core.h"
#include <cmath>

namespace rpg {
namespace {
float magnitude(const int value[3]) {
  return std::sqrt(float(value[0])*value[0] + float(value[1])*value[1] +
                   float(value[2])*value[2]);
}
float distance(const int a[3], const int b[3]) {
  float sum = 0;
  for (int s=0;s<3;++s) {
    const float difference = float(a[s])-float(b[s]);
    sum += difference*difference;
  }
  return std::sqrt(sum);
}
}

PatternMatch matchPattern(const int delta[3], const CalibrationData& calibration) {
  PatternMatch result;
  const float strength = magnitude(delta);
  if (strength < 80.0f) return result;
  result.kind = MatchKind::Uncertain;
  result.quality = Quality::Red;
  if (strength < 150.0f) return result;

  float best = 1000000.0f, second = 1000000.0f;
  uint8_t pattern = 0;
  int8_t facing = -1;
  for (uint8_t p=0;p<PATTERN_COUNT;++p) {
    if (!calibration.ready[p]) continue;
    for (uint8_t d=0;d<DIRECTION_COUNT;++d) {
      const float candidate = distance(delta,calibration.patterns[p][d]);
      if (candidate < best) {
        second = best; best = candidate;
        pattern = p+1; facing = d;
      } else if (candidate < second) second = candidate;
    }
  }
  result.distance = best;
  result.margin = second-best;
  if (pattern==0 || best>450.0f || result.margin<10.0f) return result;
  result.kind = MatchKind::Known;
  result.patternId = pattern;
  result.facing = facing;
  result.quality = best<=250.0f && result.margin>=30.0f ? Quality::Green : Quality::Orange;
  return result;
}

bool validateCalibration(const CalibrationData& calibration) {
  if (!calibration.baselineReady) return false;
  for (uint8_t t=0;t<TILE_COUNT;++t) for (uint8_t s=0;s<3;++s) {
    const float value = calibration.baselines[t][s];
    if (!std::isfinite(value) || value<1200.0f || value>2500.0f) return false;
  }
  uint8_t count = 0;
  for (uint8_t p=0;p<PATTERN_COUNT;++p) {
    if (!calibration.ready[p]) continue;
    ++count;
    for (uint8_t d=0;d<DIRECTION_COUNT;++d)
      if (magnitude(calibration.patterns[p][d])<150.0f) return false;
  }
  return count>0;
}

void TileTracker::update(const int delta[3], bool fresh, bool calibrationReady,
                         uint32_t now, const CalibrationData& calibration) {
  observation_.fresh = fresh;
  observation_.calibrationReady = calibrationReady;
  if (!fresh || !calibrationReady) {
    referenceSet_ = false;
    observation_.settling = false;
    return;
  }
  if (magnitude(delta)<=80.0f) {
    observation_.match = PatternMatch();
    observation_.observed = true;
    observation_.settling = false;
    referenceSet_ = false;
    return;
  }
  if (!referenceSet_ || distance(delta,reference_)>=35.0f) {
    for (uint8_t s=0;s<3;++s) reference_[s]=delta[s];
    referenceSet_ = true;
    stableSince_ = now;
  }
  observation_.settling = uint32_t(now-stableSince_)<SETTLE_MS;
  if (observation_.settling) return;
  observation_.match = matchPattern(delta,calibration);
  observation_.observed = true;
}
}
