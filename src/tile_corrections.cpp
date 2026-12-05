#include "tile_corrections.h"
#include <math.h>

// Source: Mugshot1981/might-and-ruin, main, bbfde4713f38811cacac7ccd6df9275e56e1a64e.
// src/spelcontroller.cpp::corrigeerTegelHerkenning. Calculations unchanged.
namespace rpg {
void corrigeerTegelHerkenning(uint8_t tegelIndex, int delta[3]) {
  for (uint8_t h = 0; h < 3; ++h)
    if (delta[h] < -4095 || delta[h] > 4095) return;

  double n = delta[0], zo = delta[1];
  switch (tegelIndex + 1) {
    case 1: n *= n < 0 ? 0.862558 : 0.956105; break;
    case 3:
      n *= n < 0 ? 0.926091 : 0.925811;
      if (zo < 0) zo *= 0.957379;
      break;
    case 13:
      if (n < 0) n *= 0.933398;
      break;
    case 16:
      n *= n < 0 ? 0.907241 : 0.947743;
      if (zo < 0) {
        double x = -zo;
        zo = -(x <= 641 ? x * 583 / 641
                       : 583 + (x - 641) * 460.75 / 420);
      }
      break;
    case 21:
      n *= n < 0 ? 0.963107 : 0.946994;
      if (zo < 0) {
        double x = -zo;
        zo = -(x <= 681 ? x * 583 / 681
                       : 583 + (x - 681) * 460.75 / 337.5);
      }
      break;
    case 30: n *= n < 0 ? 0.835993 : 1.120900; break;
    case 36:
      n *= n < 0 ? 0.818556 : 1.000000;
      if (zo < 0) zo *= 1.133801;
      break;
    default: return;
  }
  delta[0] = (int)lround(n);
  delta[1] = (int)lround(zo);
}

}
