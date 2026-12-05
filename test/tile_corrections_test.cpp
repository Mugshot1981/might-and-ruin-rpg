#include "tile_corrections.h"
#include <cassert>
#include <cstdint>
#include <iostream>

struct Example { uint8_t tile; int input[3]; int expected[3]; };
// Literal expectations cover polarity, the two piecewise joins and rounding.
static const Example examples[] = {
  {1, {1000,-1000,77}, {956,-1000,77}},
  {1, {-1000,1000,77}, {-863,1000,77}},
  {3, {1000,1000,77}, {926,1000,77}},
  {3, {-1000,-1000,77}, {-926,-957,77}},
  {13,{1000,-1000,77}, {1000,-1000,77}},
  {13,{-1000,1000,77}, {-933,1000,77}},
  {16,{1000,-640,77}, {948,-582,77}},
  {16,{-1000,-641,77}, {-907,-583,77}},
  {16,{1000,-642,77}, {948,-584,77}},
  {16,{1000,-1061,77}, {948,-1044,77}},
  {16,{1000,1000,77}, {948,1000,77}},
  {21,{1000,-680,77}, {947,-582,77}},
  {21,{-1000,-681,77}, {-963,-583,77}},
  {21,{1000,-682,77}, {947,-584,77}},
  {21,{1000,-1356,77}, {947,-1505,77}},
  {21,{1000,1000,77}, {947,1000,77}},
  {30,{1000,-1000,77}, {1121,-1000,77}},
  {30,{-1000,1000,77}, {-836,1000,77}},
  {36,{1000,1000,77}, {1000,1000,77}},
  {36,{-1000,-1000,77}, {-819,-1134,77}},
};

int main() {
  for(const Example& example:examples) {
    int actual[3]={example.input[0],example.input[1],example.input[2]};
    rpg::corrigeerTegelHerkenning(example.tile-1,actual);
    for(int s=0;s<3;++s) assert(actual[s]==example.expected[s]);
  }
  for(uint8_t tile=1;tile<=37;++tile) {
    const bool corrected=tile==1 || tile==3 || tile==13 || tile==16 ||
                         tile==21 || tile==30 || tile==36;
    if(!corrected) {
      // T02 has already been corrected by leesTegelDelta; do not apply it twice.
      int delta[3]={-876,271,-1660};
      rpg::corrigeerTegelHerkenning(tile-1,delta);
      assert(delta[0]==-876 && delta[1]==271 && delta[2]==-1660);
    }
    int zero[3]={0,0,0};
    rpg::corrigeerTegelHerkenning(tile-1,zero);
    assert(zero[0]==0 && zero[1]==0 && zero[2]==0);
    for(int invalidSensor=0;invalidSensor<3;++invalidSensor) {
      for(int invalidValue:{-4096,4096}) {
        int delta[3]={-1000,-1000,77};
        delta[invalidSensor]=invalidValue;
        const int expected[3]={delta[0],delta[1],delta[2]};
        rpg::corrigeerTegelHerkenning(tile-1,delta);
        for(int s=0;s<3;++s) assert(delta[s]==expected[s]);
      }
    }
  }
  std::cout << "Tile corrections: polarity, joins, rounding, T02 and invalid input passed\n";
}
