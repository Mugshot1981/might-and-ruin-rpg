#pragma once

#include <Arduino.h>

// ============================================================
// SMART HEX BATTLE BOARD
// CENTRALE BORDGEOMETRIE
// ============================================================
//
// Tegelindexen intern: 0..36
// Tegelnummers fysiek: 1..37
//
// Richtingen:
// 0 = NOORD
// 1 = NOORDOOST
// 2 = ZUIDOOST
// 3 = ZUID
// 4 = ZUIDWEST
// 5 = NOORDWEST
// ============================================================

constexpr byte NUM_TEGELS = 37;
constexpr byte MIDDEN_TEGEL = 19;
constexpr byte AANTAL_RICHTINGEN = 6;

// ============================================================
// RICHTINGEN
// ============================================================

enum Richting {
  NOORD = 0,
  NOORDOOST = 1,
  ZUIDOOST = 2,
  ZUID = 3,
  ZUIDWEST = 4,
  NOORDWEST = 5
};

extern const char* const richtingNaam[AANTAL_RICHTINGEN];

// ============================================================
// FYSIEKE TEGELCONFIGURATIE
// ============================================================

struct Tegel {
  byte nummer;
  byte muxIndex;  // Compatibiliteitsveld: zone-index 0..6.
  byte groenKanaal;  // Virtueel kanaal: lokale Hall-poort * 3.
  byte geelKanaal;
  byte blauwKanaal;
  byte eersteLed;
};

extern const Tegel tegels[NUM_TEGELS];

// Aantal directe buren per tegel.
extern const byte aantalBuren[NUM_TEGELS];

// Fysieke tegELNUMMERS van de directe buren.
// Niet gebruikte posities bevatten 0.
extern const byte buren[NUM_TEGELS][AANTAL_RICHTINGEN];

// Canonieke bordcoördinaten.
extern const int bordX[NUM_TEGELS];
extern const int bordY[NUM_TEGELS];

// Richtingsvectoren:
// N, NO, ZO, Z, ZW, NW.
extern const int richtingDX[AANTAL_RICHTINGEN];
extern const int richtingDY[AANTAL_RICHTINGEN];

// Geeft de richting van een direct aangrenzende tegel.
//
// van en naar zijn INDEXEN 0..36.
//
// Return:
// 0..5 = richting
// -1   = ongeldig of niet direct aangrenzend
int richtingVanTegelNaarTegel(
  byte van,
  byte naar
);

// Geeft de tegelindex één stap in een richting.
//
// vanaf is INDEX 0..36.
//
// Return:
// 0..36 = gevonden tegelindex
// -1    = buiten het bord / ongeldig
int tegelInRichting(
  byte vanaf,
  int richting
);

// Maakt van een plaatsingshex plus gekozen zijde
// één concrete gedeelde bordrand.
//
// plaatsingsTegel is een fysiek tegelnummer 1..37.
// richting gebruikt N, NO, ZO, Z, ZW, NW.
//
// tegelA en tegelB worden fysieke tegelnummers 1..37.
// Buitenranden leveren false op.
bool maakBordRand(
  byte plaatsingsTegel,
  byte richting,
  byte& tegelA,
  byte& tegelB
);

// Controleert twee tegelparen als dezelfde bordrand,
// onafhankelijk van de volgorde van de tegels.
bool zijnDezelfdeBordRand(
  byte tegelA1,
  byte tegelB1,
  byte tegelA2,
  byte tegelB2
);

// Controleert of twee tegelindexen direct buren zijn.
bool zijnBuren(
  byte tegelA,
  byte tegelB
);