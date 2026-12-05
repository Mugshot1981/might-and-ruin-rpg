#include "physical_core.h"
#include <assert.h>
#include <stdint.h>
#include <iostream>
#include <limits>

using namespace rpg;

static CalibrationData fixture() {
  CalibrationData c;
  c.baselineReady = true;
  for (int tile = 0; tile < TILE_COUNT; ++tile)
    for (int sensor = 0; sensor < 3; ++sensor) c.baselines[tile][sensor] = 1800;
  c.ready[0] = true;
  const int patterns[6][3] = {
    {400,0,0},{0,400,0},{0,0,400},{-400,0,0},{0,-400,0},{0,0,-400}
  };
  for (int d = 0; d < 6; ++d)
    for (int s = 0; s < 3; ++s) c.patterns[0][d][s] = patterns[d][s];
  return c;
}

int main() {
  CalibrationData c = fixture();
  int north[3] = {400,0,0}, east[3] = {0,400,0}, empty[3] = {0,0,0};
  PatternMatch m = matchPattern(north,c);
  assert(m.kind == MatchKind::Known && m.patternId == 1 && m.facing == 0);
  assert(m.quality == Quality::Green);
  assert(matchPattern(east,c).facing == 1);
  assert(matchPattern(empty,c).kind == MatchKind::Empty);
  int partial[3] = {100,0,0};
  assert(matchPattern(partial,c).kind == MatchKind::Uncertain);
  CalibrationData ambiguous = c;
  ambiguous.ready[1] = true;
  for (int d=0;d<6;++d) for(int s=0;s<3;++s)
    ambiguous.patterns[1][d][s]=c.patterns[0][d][s];
  assert(matchPattern(north,ambiguous).kind == MatchKind::Uncertain);
  CalibrationData unavailable = c;
  unavailable.ready[0] = false;
  assert(matchPattern(north,unavailable).kind == MatchKind::Uncertain);
  assert(validateCalibration(c));
  c.baselines[2][0] = std::numeric_limits<float>::quiet_NaN();
  assert(!validateCalibration(c));
  c = fixture();
  c.baselines[2][0] = 1199;
  assert(!validateCalibration(c));
  c = fixture();

  TileTracker tracker;
  tracker.update(north,true,true,100,c);
  assert(tracker.observation().settling && !tracker.observation().observed);
  tracker.update(north,true,true,599,c);
  assert(!tracker.observation().observed);
  tracker.update(north,true,true,600,c);
  assert(tracker.observation().observed && tracker.observation().match.patternId==1);
  tracker.update(east,true,true,700,c);
  assert(tracker.observation().settling);
  tracker.update(east,true,true,1200,c);
  assert(tracker.observation().match.facing==1);
  tracker.update(empty,true,true,1201,c);
  assert(tracker.observation().match.kind==MatchKind::Empty);

  tracker.update(north,true,true,2000,c);
  tracker.update(north,true,true,2500,c);
  tracker.update(north,false,true,3000,c);
  assert(!tracker.observation().fresh && tracker.observation().match.patternId==1);
  tracker.update(north,true,true,9000,c);
  assert(tracker.observation().settling);
  tracker.update(north,true,true,9500,c);
  assert(!tracker.observation().settling && tracker.observation().fresh);
  tracker.update(north,true,false,9600,c);
  assert(!tracker.observation().calibrationReady);

  TileTracker wrapped;
  wrapped.update(north,true,true,UINT32_MAX-200,c);
  wrapped.update(north,true,true,299,c);
  assert(wrapped.observation().observed && wrapped.observation().match.facing==0);
  std::cout << "Physical core: all checks passed\n";
}
