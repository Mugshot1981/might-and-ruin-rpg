#include "bord.h"

const char* const richtingNaam[AANTAL_RICHTINGEN] = {
  "NOORD", "NOORDOOST", "ZUIDOOST", "ZUID", "ZUIDWEST", "NOORDWEST"
};

// Oude veldnamen blijven behouden voor de bestaande kalibratie-API.
// muxIndex = zone; kanalen = lokale Hall-aansluiting * 3 + sensor.
const Tegel tegels[NUM_TEGELS] = {
  {1, 0, 0, 1, 2, 0},
  {2, 0, 3, 4, 5, 6},
  {3, 0, 6, 7, 8, 12},
  {4, 5, 0, 1, 2, 150},
  {5, 0, 9, 10, 11, 18},
  {6, 1, 0, 1, 2, 30},
  {7, 5, 3, 4, 5, 156},
  {8, 5, 12, 13, 14, 174},
  {9, 0, 12, 13, 14, 24},
  {10, 1, 3, 4, 5, 36},
  {11, 5, 9, 10, 11, 162},
  {12, 6, 0, 1, 2, 180},
  {13, 1, 6, 7, 8, 42},
  {14, 5, 6, 7, 8, 168},
  {15, 6, 3, 4, 5, 186},
  {16, 6, 6, 7, 8, 192},
  {17, 1, 9, 10, 11, 48},
  {18, 4, 0, 1, 2, 144},
  {19, 6, 9, 10, 11, 198},
  {20, 1, 12, 13, 14, 54},
  {21, 4, 3, 4, 5, 120},
  {22, 6, 12, 13, 14, 204},
  {23, 6, 15, 16, 17, 210},
  {24, 2, 0, 1, 2, 60},
  {25, 4, 6, 7, 8, 126},
  {26, 6, 18, 19, 20, 216},
  {27, 2, 3, 4, 5, 66},
  {28, 4, 9, 10, 11, 132},
  {29, 3, 0, 1, 2, 114},
  {30, 2, 6, 7, 8, 84},
  {31, 2, 9, 10, 11, 72},
  {32, 4, 12, 13, 14, 138},
  {33, 3, 3, 4, 5, 90},
  {34, 2, 12, 13, 14, 78},
  {35, 3, 6, 7, 8, 96},
  {36, 3, 9, 10, 11, 102},
  {37, 3, 12, 13, 14, 108},
};

const byte aantalBuren[NUM_TEGELS] = {
  3, 4, 4, 4, 6, 4, 3, 6, 6, 3, 6, 6, 6, 4, 6, 6, 4, 6, 6, 6, 4, 6, 6, 4, 6, 6, 6, 3, 6, 6, 3, 4, 6, 4, 4, 4, 3
};

const byte buren[NUM_TEGELS][AANTAL_RICHTINGEN] = {
  {5, 3, 2, 0, 0, 0}, // T01
  {8, 5, 1, 4, 0, 0}, // T02
  {9, 6, 1, 5, 0, 0}, // T03
  {11, 8, 2, 7, 0, 0}, // T04
  {12, 9, 3, 1, 2, 8}, // T05
  {13, 10, 3, 9, 0, 0}, // T06
  {14, 11, 4, 0, 0, 0}, // T07
  {15, 12, 5, 2, 4, 11}, // T08
  {16, 13, 6, 3, 5, 12}, // T09
  {17, 6, 13, 0, 0, 0}, // T10
  {18, 15, 8, 4, 7, 14}, // T11
  {19, 16, 9, 5, 8, 15}, // T12
  {20, 17, 10, 6, 9, 16}, // T13
  {21, 18, 11, 7, 0, 0}, // T14
  {22, 19, 12, 8, 11, 18}, // T15
  {23, 20, 13, 9, 12, 19}, // T16
  {24, 10, 13, 20, 0, 0}, // T17
  {25, 22, 15, 11, 14, 21}, // T18
  {26, 23, 16, 12, 15, 22}, // T19
  {27, 24, 17, 13, 16, 23}, // T20
  {28, 25, 18, 14, 0, 0}, // T21
  {29, 26, 19, 15, 18, 25}, // T22
  {30, 27, 20, 16, 19, 26}, // T23
  {31, 17, 20, 27, 0, 0}, // T24
  {32, 29, 22, 18, 21, 28}, // T25
  {33, 30, 23, 19, 22, 29}, // T26
  {34, 31, 24, 20, 23, 30}, // T27
  {32, 25, 21, 0, 0, 0}, // T28
  {35, 33, 26, 22, 25, 32}, // T29
  {36, 34, 27, 23, 26, 33}, // T30
  {24, 27, 34, 0, 0, 0}, // T31
  {35, 29, 25, 28, 0, 0}, // T32
  {37, 36, 30, 26, 29, 35}, // T33
  {31, 27, 30, 36, 0, 0}, // T34
  {37, 33, 29, 32, 0, 0}, // T35
  {34, 30, 33, 37, 0, 0}, // T36
  {36, 33, 35, 0, 0, 0}, // T37
};

// T01 zuid, T37 noord; positieve X is rechts op het fysieke bord.
const int bordX[NUM_TEGELS] = {
  0, -1, 1, -2, 0, 2, -3, -1, 1, 3, -2, 0, 2, -3, -1, 1, 3, -2, 0, 2, -3, -1, 1, 3, -2, 0, 2, -3, -1, 1, 3, -2, 0, 2, -1, 1, 0
};
const int bordY[NUM_TEGELS] = {
  6, 5, 5, 4, 4, 4, 3, 3, 3, 3, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, -1, -1, -1, -1, -2, -2, -2, -3, -3, -3, -3, -4, -4, -4, -5, -5, -6
};

const int richtingDX[6] = {0, 1, 1, 0, -1, -1};
const int richtingDY[6] = {-2, -1, 1, 2, 1, -1};

// ============================================================
// RICHTING TUSSEN TWEE AANGRENZENDE TEGELS
// ============================================================

int richtingVanTegelNaarTegel(
  byte van,
  byte naar
) {
  if (
    van >= NUM_TEGELS ||
    naar >= NUM_TEGELS
  ) {
    return -1;
  }

  int verschilX =
    bordX[naar] - bordX[van];

  int verschilY =
    bordY[naar] - bordY[van];

  for (
    int richting = 0;
    richting < AANTAL_RICHTINGEN;
    richting++
  ) {
    if (
      verschilX == richtingDX[richting] &&
      verschilY == richtingDY[richting]
    ) {
      return richting;
    }
  }

  return -1;
}


// ============================================================
// TEGEL ÉÉN STAP IN EEN RICHTING
// ============================================================

int tegelInRichting(
  byte vanaf,
  int richting
) {
  if (
    vanaf >= NUM_TEGELS ||
    richting < 0 ||
    richting >= AANTAL_RICHTINGEN
  ) {
    return -1;
  }

  int doelX =
    bordX[vanaf] +
    richtingDX[richting];

  int doelY =
    bordY[vanaf] +
    richtingDY[richting];

  for (
    byte i = 0;
    i < NUM_TEGELS;
    i++
  ) {
    if (
      bordX[i] == doelX &&
      bordY[i] == doelY
    ) {
      return i;
    }
  }

  return -1;
}


// ============================================================
// ALGEMENE BORDRANDEN
// ============================================================

bool maakBordRand(
  byte plaatsingsTegel,
  byte richting,
  byte& tegelA,
  byte& tegelB
) {
  tegelA = 0;
  tegelB = 0;

  if (
    plaatsingsTegel < 1 ||
    plaatsingsTegel > NUM_TEGELS ||
    richting >= AANTAL_RICHTINGEN
  ) {
    return false;
  }

  int andereTegelIndex =
    tegelInRichting(
      (byte)(plaatsingsTegel - 1),
      richting
    );

  if (
    andereTegelIndex < 0 ||
    andereTegelIndex >= NUM_TEGELS
  ) {
    return false;
  }

  tegelA = plaatsingsTegel;
  tegelB =
    (byte)(andereTegelIndex + 1);

  return true;
}

bool zijnDezelfdeBordRand(
  byte tegelA1,
  byte tegelB1,
  byte tegelA2,
  byte tegelB2
) {
  if (
    tegelA1 < 1 ||
    tegelA1 > NUM_TEGELS ||
    tegelB1 < 1 ||
    tegelB1 > NUM_TEGELS ||
    tegelA2 < 1 ||
    tegelA2 > NUM_TEGELS ||
    tegelB2 < 1 ||
    tegelB2 > NUM_TEGELS
  ) {
    return false;
  }

  return
    (
      tegelA1 == tegelA2 &&
      tegelB1 == tegelB2
    ) ||
    (
      tegelA1 == tegelB2 &&
      tegelB1 == tegelA2
    );
}


// ============================================================
// BURENCONTROLE
// ============================================================

bool zijnBuren(
  byte tegelA,
  byte tegelB
) {
  return
    richtingVanTegelNaarTegel(
      tegelA,
      tegelB
    ) >= 0;
}