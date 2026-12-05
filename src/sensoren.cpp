#include "sensoren.h"
#include "hardware37.h"
#include "kalibratie.h"
#include "driver/twai.h"
#include "freertos/task.h"
#include <math.h>

namespace {
struct Meting {
  uint16_t raw[3] = {};
  uint16_t scan = 0;
  uint32_t tijd = 0;
  bool bekend = false;
};
struct Zone {
  uint32_t boot = 0;
  uint32_t tijd = 0;
  bool bekend = false;
  bool geldig = false;
  byte fwMajor = 0, fwMinor = 0;
};
Meting metingen[NUM_TEGELS];
SensorMoment gebruiktMoment[NUM_TEGELS];
Zone zones[7];
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
bool gereed = false;
bool herstart = false;
uint32_t generatie = 0;
struct ZoneReset {
  byte zone = 0, fase = 0;
  uint32_t bootVoor = 0, sinds = 0;
};
ZoneReset zoneReset;
bool bevestigdeZoneReset = false;

// Aanroepen binnen mux; alle Hall-kanalen moeten na de nieuwe boot vers zijn.
void werkZoneResetBij(uint32_t nu) {
  if (zoneReset.fase != 1) return;
  byte z = zoneReset.zone - 1;
  bool klaar = zones[z].bekend && zones[z].geldig &&
               zones[z].boot != zoneReset.bootVoor && nu - zones[z].tijd <= 2500;
  for (byte i = 0; i < ZONE_TEGELS[z]; ++i) {
    const Meting& m = metingen[HALL_VOLGORDE[z][i] - 1];
    if (!m.bekend || nu - m.tijd > 1500) klaar = false;
  }
  if (klaar) {
    zoneReset.fase = 2;
    bevestigdeZoneReset = true;
  } else if (nu - zoneReset.sinds >= 12000) {
    zoneReset.fase = 3;
  }
}

uint16_t lees16(const uint8_t* p) {
  return uint16_t(p[0]) | (uint16_t(p[1]) << 8);
}
uint32_t lees32(const uint8_t* p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
      (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}
bool geldig(byte t, uint32_t nu) {
  const Zone& z = zones[tegels[t].muxIndex];
  const Meting& m = metingen[t];
  return gereed && z.bekend && z.geldig && m.bekend &&
      nu - z.tijd <= 2500 && nu - m.tijd <= 1500;
}

void ontvangTaak(void*) {
  for (;;) {
    twai_message_t bericht = {};
    if (twai_receive(&bericht, pdMS_TO_TICKS(20)) != ESP_OK) {
      twai_status_info_t status = {};
      if (twai_get_status_info(&status) == ESP_OK) {
        if (status.state == TWAI_STATE_BUS_OFF) twai_initiate_recovery();
        else if (status.state == TWAI_STATE_STOPPED) twai_start();
      }
      continue;
    }
    if (bericht.extd || bericht.rtr || bericht.data_length_code != 8) continue;
    const uint32_t nu = millis();
    const uint32_t id = bericht.identifier;
    if (id >= 0x181 && id <= 0x187) {
      byte z = id - 0x181;
      uint32_t boot = lees32(&bericht.data[4]);
      portENTER_CRITICAL(&mux);
      Zone& zone = zones[z];
      if (!zone.bekend || zone.boot != boot) {
        if (zone.bekend) herstart = true;
        ++generatie;
        for (byte i = 0; i < ZONE_TEGELS[z]; ++i)
          metingen[HALL_VOLGORDE[z][i] - 1] = Meting{};
      }
      zone.boot = boot;
      zone.fwMajor = bericht.data[1];
      zone.fwMinor = bericht.data[2];
      zone.bekend = true;
      zone.geldig = bericht.data[0] == 1 && bericht.data[3] == ZONE_TEGELS[z];
      zone.tijd = nu;
      portEXIT_CRITICAL(&mux);
      continue;
    }
    if (id < 0x210 || id > 0x276) continue;
    int z = (id - 0x200) / 16 - 1;
    byte lokaal = (id - 0x200) % 16;
    if (z < 0 || z >= 7 || lokaal >= ZONE_TEGELS[z]) continue;
    uint16_t raw[3];
    bool bereikGoed = true;
    for (byte h = 0; h < 3; ++h) {
      raw[h] = lees16(&bericht.data[h * 2]);
      if (raw[h] > 4095) bereikGoed = false;
    }
    if (!bereikGoed) continue;
    uint16_t scan = lees16(&bericht.data[6]);
    portENTER_CRITICAL(&mux);
    Meting& m = metingen[HALL_VOLGORDE[z][lokaal] - 1];
    const uint16_t verschil = uint16_t(scan - m.scan);
    if (zones[z].geldig && nu - zones[z].tijd <= 2500 &&
        (!m.bekend || nu - m.tijd > 1500 || (verschil > 0 && verschil < 32768))) {
      memcpy(m.raw, raw, sizeof(raw));
      m.scan = scan;
      m.tijd = nu;
      m.bekend = true;
    }
    portEXIT_CRITICAL(&mux);
  }
}
}

void initialiseerSensoren() {
  twai_general_config_t config = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_4, GPIO_NUM_5, TWAI_MODE_NORMAL);
  config.rx_queue_len = 256;
  twai_timing_config_t timing = TWAI_TIMING_CONFIG_125KBITS();
  twai_filter_config_t filter = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  esp_err_t fout = twai_driver_install(&config, &timing, &filter);
  if (fout == ESP_OK) {
    fout = twai_start();
    if (fout != ESP_OK) twai_driver_uninstall();
  }
  if (fout == ESP_OK) {
    gereed = true;
    if (xTaskCreatePinnedToCore(ontvangTaak, "hall-can", 4096, nullptr,
                               3, nullptr, 1) != pdPASS) {
      gereed = false;
      twai_stop();
      twai_driver_uninstall();
      fout = ESP_ERR_NO_MEM;
    }
  }
  Serial.printf("HALL_CAN | START=%s | TX=4 | RX=5 | 125kbit/s\n", esp_err_to_name(fout));
}

void verwerkSensoren() {
  portENTER_CRITICAL(&mux);
  werkZoneResetBij(millis());
  bool opnieuw = herstart;
  herstart = false;
  portEXIT_CRITICAL(&mux);
  if (opnieuw) {
    baselineGereed = false;
    Serial.println("HALL_CAN | ZONE_HERSTART | Nieuwe bordbaseline vereist");
  }
}

bool sensorMetingActueel(byte t) {
  if (t >= NUM_TEGELS) return false;
  portENTER_CRITICAL(&mux);
  bool resultaat = geldig(t, millis());
  portEXIT_CRITICAL(&mux);
  return resultaat;
}

bool sensorenActueel() {
  bool resultaat = true;
  portENTER_CRITICAL(&mux);
  if (herstart) resultaat = false;
  uint32_t nu = millis();
  for (byte t = 0; t < NUM_TEGELS; ++t)
    if (!geldig(t, nu)) resultaat = false;
  portEXIT_CRITICAL(&mux);
  return resultaat;
}

void leesTegelRaw(byte t, float raw[3]) {
  portENTER_CRITICAL(&mux);
  for (byte h = 0; h < 3; ++h)
    raw[h] = t < NUM_TEGELS && metingen[t].bekend ? metingen[t].raw[h] : 0;
  portEXIT_CRITICAL(&mux);
}

void leesTegelDelta(byte t, int delta[3]) {
  portENTER_CRITICAL(&mux);
  bool actueel = t < NUM_TEGELS && geldig(t, millis());
  if (t < NUM_TEGELS) {
    SensorMoment& m = gebruiktMoment[t];
    m.bekend = metingen[t].bekend;
    m.actueel = actueel;
    m.scan = metingen[t].scan;
    m.tijd = metingen[t].tijd;
    m.boot = zones[tegels[t].muxIndex].boot;
    for (byte h = 0; h < 3; ++h) {
      m.raw[h] = metingen[t].raw[h];
      m.baseline[h] = baseline[t][h];
    }
  }
  for (byte h = 0; h < 3; ++h)
    delta[h] = actueel ? lroundf(metingen[t].raw[h] - baseline[t][h]) : 4096;
  portEXIT_CRITICAL(&mux);

  // Gevoeligheidscorrectie uitsluitend voor tegel 2.
  if (actueel && tegels[t].nummer == 2) {
    delta[0] = lroundf(delta[0] *
        (delta[0] < 0 ? 0.876173f : 0.933647f));

    if (delta[2] < 0) {
      const float x = -float(delta[2]);
      const float gecorrigeerd = x <= 325.0f
          ? x * 658.5f / 325.0f
          : 658.5f + (x - 325.0f) * 339.0f / 411.0f;
      delta[2] = lroundf(-gecorrigeerd);
    } else {
      delta[2] = lroundf(delta[2] * 1.660443f);
    }
  }
}

float leesMuxKanaal(byte zone, byte kanaal, int aantalMetingen) {
  (void)aantalMetingen;
  byte lokaal = kanaal / 3;
  if (zone >= 7 || lokaal >= ZONE_TEGELS[zone]) return NAN;
  byte t = HALL_VOLGORDE[zone][lokaal] - 1;
  if (!sensorMetingActueel(t)) return NAN;
  float raw[3];
  leesTegelRaw(t, raw);
  return raw[kanaal % 3];
}

bool wachtOpNieuweTegelMeting(byte t, uint32_t timeoutMs) {
  if (t >= NUM_TEGELS) return false;
  portENTER_CRITICAL(&mux);
  uint16_t vorige = metingen[t].scan;
  uint32_t epoch = generatie;
  portEXIT_CRITICAL(&mux);
  uint32_t begin = millis();
  do {
    portENTER_CRITICAL(&mux);
    bool nieuw = geldig(t, millis()) && metingen[t].scan != vorige;
    bool zelfdeBoot = generatie == epoch;
    portEXIT_CRITICAL(&mux);
    if (!zelfdeBoot) return false;
    if (nieuw) return true;
    delay(1);
  } while (millis() - begin < timeoutMs);
  return false;
}

bool meetHallBaselines(float uit[NUM_TEGELS][3], int alleenTegel) {
  if (alleenTegel < -1 || alleenTegel >= NUM_TEGELS || !sensorenActueel()) return false;
  uint32_t som[NUM_TEGELS][3] = {};
  uint16_t vorige[NUM_TEGELS];
  byte aantal[NUM_TEGELS] = {};
  portENTER_CRITICAL(&mux);
  uint32_t epoch = generatie;
  for (byte t = 0; t < NUM_TEGELS; ++t) vorige[t] = metingen[t].scan;
  portEXIT_CRITICAL(&mux);
  uint32_t begin = millis();
  do {
    bool compleet = true;
    bool fout = false;
    portENTER_CRITICAL(&mux);
    if (generatie != epoch) fout = true;
    for (byte t = 0; t < NUM_TEGELS; ++t) {
      if (alleenTegel >= 0 && t != alleenTegel) continue;
      if (!geldig(t, millis())) { fout = true; continue; }
      if (aantal[t] < 10 && metingen[t].scan != vorige[t]) {
        vorige[t] = metingen[t].scan;
        for (byte h = 0; h < 3; ++h) som[t][h] += metingen[t].raw[h];
        ++aantal[t];
      }
      if (aantal[t] < 10) compleet = false;
    }
    if (compleet && !fout && alleenTegel < 0) herstart = false;
    portEXIT_CRITICAL(&mux);
    if (fout) return false;
    if (compleet) {
      for (byte t = 0; t < NUM_TEGELS; ++t) {
        if (alleenTegel >= 0 && t != alleenTegel) continue;
        for (byte h = 0; h < 3; ++h) uit[t][h] = som[t][h] / 10.0f;
      }
      return true;
    }
    delay(1);
  } while (millis() - begin < 8000);
  return false;
}

void leesZoneHerstartInfo(byte zoneNummer, ZoneHerstartInfo& uit) {
  uit = ZoneHerstartInfo{};
  if (zoneNummer < 1 || zoneNummer > 7) return;
  byte z = zoneNummer - 1;
  portENTER_CRITICAL(&mux);
  uint32_t nu = millis();
  werkZoneResetBij(nu);
  const Zone& zone = zones[z];
  uit.online = gereed && zone.bekend && zone.geldig && nu - zone.tijd <= 2500;
  for (byte i = 0; i < ZONE_TEGELS[z]; ++i) {
    const Meting& m = metingen[HALL_VOLGORDE[z][i] - 1];
    if (!m.bekend || nu - m.tijd > 1500) uit.online = false;
  }
  uit.ondersteund = zone.geldig &&
    (zone.fwMajor > 1 || (zone.fwMajor == 1 && zone.fwMinor >= 2));
  if (zoneReset.zone == zoneNummer) uit.fase = zoneReset.fase;
  portEXIT_CRITICAL(&mux);
}

bool zoneHerstartLeegmetingToegestaan() {
  portENTER_CRITICAL(&mux);
  bool toegestaan = bevestigdeZoneReset;
  portEXIT_CRITICAL(&mux);
  return toegestaan && sensorenActueel();
}

bool vraagZoneHerstart(byte zoneNummer, String& fout) {
  fout = "";
  if (zoneNummer < 1 || zoneNummer > 7) {
    fout = "Choose a zone from 1 to 7."; return false;
  }
  twai_status_info_t can = {};
  if (twai_get_status_info(&can) != ESP_OK || can.state != TWAI_STATE_RUNNING) {
    fout = "CAN is niet gereed. Er is geen reset verstuurd."; return false;
  }
  byte z = zoneNummer - 1;
  uint32_t boot = 0;
  portENTER_CRITICAL(&mux);
  uint32_t nu = millis();
  werkZoneResetBij(nu);
  bool bezig = zoneReset.fase == 1;
  bool statusVers = gereed && zones[z].bekend && zones[z].geldig &&
                    nu - zones[z].tijd <= 2500;
  bool ondersteund = zones[z].fwMajor > 1 ||
    (zones[z].fwMajor == 1 && zones[z].fwMinor >= 2);
  if (!bezig && statusVers && ondersteund) {
    boot = zones[z].boot;
    zoneReset.zone = zoneNummer;
    zoneReset.fase = 1;
    zoneReset.bootVoor = boot;
    zoneReset.sinds = nu;
    bevestigdeZoneReset = false;
  }
  portEXIT_CRITICAL(&mux);
  if (bezig) { fout = "Er wordt al een zone herstart."; return false; }
  if (!statusVers) { fout = "Geen actuele zonestatus; reset is niet verstuurd."; return false; }
  if (!ondersteund) { fout = "Deze zone meldt geen resetfirmware 1.2 of nieuwer."; return false; }
  twai_message_t bericht = {};
  bericht.identifier = 0x500UL + zoneNummer;
  bericht.data_length_code = 8;
  bericht.data[0] = 'R'; bericht.data[1] = 'S';
  bericht.data[2] = 'T'; bericht.data[3] = 1;
  for (byte i = 0; i < 4; ++i) bericht.data[4+i] = uint8_t(boot >> (8*i));
  esp_err_t resultaat = twai_transmit(&bericht, pdMS_TO_TICKS(20));
  if (resultaat != ESP_OK) {
    portENTER_CRITICAL(&mux);
    zoneReset.fase = 3;
    portEXIT_CRITICAL(&mux);
    fout = "Reset kon niet via CAN worden verstuurd.";
    return false;
  }
  Serial.printf("ZONE_RESET | VERZOCHT | ZONE=%u | BOOT=%08lX\n",
                unsigned(zoneNummer), (unsigned long)boot);
  return true;
}

void leesSensorMoment(byte t, SensorMoment& uit, bool gebruikt) {
  uit = SensorMoment{};
  if (t >= NUM_TEGELS) return;
  portENTER_CRITICAL(&mux);
  if (gebruikt) uit = gebruiktMoment[t];
  else {
    uit.bekend = metingen[t].bekend;
    uit.actueel = geldig(t, millis());
    uit.scan = metingen[t].scan;
    uit.tijd = metingen[t].tijd;
    uit.boot = zones[tegels[t].muxIndex].boot;
    for (byte h = 0; h < 3; ++h) {
      uit.raw[h] = metingen[t].raw[h];
      uit.baseline[h] = baseline[t][h];
    }
  }
  portEXIT_CRITICAL(&mux);
}
