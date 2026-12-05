#include "board_service.h"
#include "calibration_store.h"
#include "kalibratie.h"
#include "sensoren.h"
#include <FastLED.h>
#include <cassert>
#include <iostream>

// Only external I/O is replaced. updateBoard, settling and matching are real.
const CRGB CRGB::Black(0,0,0);
const CRGB CRGB::White(255,255,255);
const Tegel tegels[NUM_TEGELS] = {};
float baseline[NUM_TEGELS][3] = {};
bool baselineGereed = true;
static rpg::CalibrationData calibration;
static int measurements[NUM_TEGELS][3] = {};
static bool fresh = true;

namespace rpg {
const CalibrationData& physicalCalibration() { return calibration; }
}
bool sensorMetingActueel(byte tile) { return tile<NUM_TEGELS && fresh; }
void leesTegelDelta(byte tile,int delta[3]) {
  for(int s=0;s<3;++s) delta[s]=measurements[tile][s];
}
void verstuurLedUitvoer37(const CRGB*,uint8_t) {}

struct Example { uint8_t tile; int input[3]; int corrected[3]; };
static const Example examples[] = {
  {1, {-1000,271,-333}, {-863,271,-333}},
  {3, {-1000,-1000,-333}, {-926,-957,-333}},
  {13,{-1000,271,-333}, {-933,271,-333}},
  {16,{-1000,-641,-333}, {-907,-583,-333}},
  {21,{-1000,-681,-333}, {-963,-583,-333}},
  {30,{-1000,271,-333}, {-836,271,-333}},
  {36,{-1000,-1000,-333}, {-819,-1134,-333}},
};

int main() {
  uint32_t now=100;
  for(const Example& example:examples) {
    calibration=rpg::CalibrationData();
    for(int p=0;p<2;++p) {
      calibration.ready[p]=true;
      for(int d=0;d<6;++d) {
        calibration.patterns[p][d][0]=2000+p*300+d*100;
        calibration.patterns[p][d][1]=1500;
        calibration.patterns[p][d][2]=1000;
      }
    }
    for(int s=0;s<3;++s) {
      measurements[example.tile-1][s]=example.input[s];
      calibration.patterns[0][0][s]=example.corrected[s];
      // Without correction the other physical pattern wins exactly.
      calibration.patterns[1][2][s]=example.input[s];
    }
    const rpg::PatternMatch raw=rpg::matchPattern(example.input,calibration);
    assert(raw.kind==rpg::MatchKind::Known && raw.patternId==2);
    rpg::updateBoard(now);
    rpg::updateBoard(now+500);
    const rpg::TileObservation& observation=rpg::tileObservation(example.tile-1);
    if(observation.match.patternId!=1 || observation.match.facing!=0) {
      std::cerr << "T" << int(example.tile)
                << ": expected corrected pattern 1/N, observed pattern "
                << int(observation.match.patternId) << "/"
                << int(observation.match.facing) << "\n";
      return 1;
    }
    assert(observation.fresh && !observation.settling);
    for(int s=0;s<3;++s) measurements[example.tile-1][s]=0;
    rpg::updateBoard(now+501);
    assert(rpg::tileObservation(example.tile-1).match.kind==rpg::MatchKind::Empty);
    now+=1000;
  }
  fresh=false;
  rpg::updateBoard(now);
  assert(!rpg::tileObservation(0).fresh);
  std::cout << "Board corrections: all seven tiles recognized through updateBoard\n";
}
