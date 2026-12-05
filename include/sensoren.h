#pragma once

#include <Arduino.h>
#include "bord.h"

// ============================================================
// HALL-SENSOREN EN MULTIPLEXERS
// ============================================================

void initialiseerSensoren();

float leesMuxKanaal(
  byte muxIndex,
  byte kanaal,
  int aantalMetingen = 16
);

void leesTegelRaw(byte tegelIndex, float raw[3]);
void leesTegelDelta(byte tegelIndex, int delta[3]);

// Online betekent verse Hall-metingen én geldige zonestatus.
void verwerkSensoren();
bool sensorenActueel();
bool sensorMetingActueel(byte tegelIndex);
bool wachtOpNieuweTegelMeting(byte tegelIndex, uint32_t timeoutMs = 1500);
bool meetHallBaselines(float uit[NUM_TEGELS][3], int alleenTegel = -1);

// Kopie van één CAN-meting plus de op dat moment gebruikte baseline.
struct SensorMoment {
  uint16_t raw[3]{};
  float baseline[3]{};
  uint16_t scan = 0;
  uint32_t tijd = 0, boot = 0;
  bool bekend = false, actueel = false;
};
void leesSensorMoment(byte tegel, SensorMoment& uit, bool gebruikt = false);

// Alleen onderhoud buiten de battle. Zone is 1..7, fase: 0 idle, 1 wacht, 2 bevestigd, 3 timeout/fout.
struct ZoneHerstartInfo {
  bool online = false;
  bool ondersteund = false;
  byte fase = 0;
};
bool vraagZoneHerstart(byte zone, String& fout);
void leesZoneHerstartInfo(byte zone, ZoneHerstartInfo& uit);
bool zoneHerstartLeegmetingToegestaan();
