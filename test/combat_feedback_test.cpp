#include "combat_fixture.h"
#include "combat_feedback.h"
#include "calibration_store.h"
#include "kalibratie.h"
#include "sensoren.h"
#include <FastLED.h>
#include <array>
const CRGB CRGB::Black(0,0,0),CRGB::White(255,255,255);
bool baselineGereed=false;
float baseline[NUM_TEGELS][3]={};
static std::array<CRGB,NUM_TEGELS*6> pixels;
namespace rpg {
const CalibrationData& physicalCalibration() {static CalibrationData value;return value;}
}
bool sensorMetingActueel(byte) {return false;}
void leesTegelDelta(byte,int*) {}
void verstuurLedUitvoer37(const CRGB* frame,uint8_t) {for(size_t i=0;i<pixels.size();++i)pixels[i]=frame[i];}
int main() {
  using namespace rpg;
  CombatFixture f;auto& second=f.seeds[5];second.id=6;second.pattern=4;second.team=CombatTeam::Enemy;second.ai=CombatAi::Melee;
  second.tile=12;second.facing=3;second.stats=CombatStats(30,10);f.put(4,12,3);
  require(f.engine.start(f.seeds,4,123,f.board,0)==CombatError::Ok,"Start two-mob LED test");f.put(1,-1,0);f.tick();
  BoardOverlay frame;const PieceSighting enemies[]={locatePiece(f.board,3),locatePiece(f.board,4)};combatFeedback(f.engine,enemies,2,frame);
  require(frame.tiles[18].active && frame.tiles[18].red>frame.tiles[18].green,
          "A configured AI monster receives a distinct enemy cue");
  require(frame.tiles[12].active && frame.tiles[12].red>frame.tiles[12].green,"Every configured monster receives its own physical cue");
  require(frame.tiles[11].active && frame.tiles[4].active && frame.tiles[4].green>frame.tiles[4].red,
          "Lifting the active hero shows its origin and a one-AP destination");
  setBoardOverlay(&frame);updateBoard(100);
  const int first=tegels[18].eersteLed;
  require(pixels[first].r==frame.tiles[18].red && pixels[first].g==frame.tiles[18].green,
          "The real LED renderer must apply combat hints at the canonical physical pixel offset");
  require(!tileObservation(18).fresh,"Drawing a cue must never forge a physical observation");
  setBoardOverlay(nullptr);updateBoard(200);
  for(const auto& pixel:pixels)require(!pixel.r && !pixel.g && !pixel.b,"Clearing the overlay restores the normal board renderer");
  std::cout<<"Combat LED feedback checks passed\n";
}
