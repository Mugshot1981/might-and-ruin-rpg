#include "leduitvoer37.h"
#include "hardware37.h"
#include "driver/rmt.h"
#include "driver/gpio.h"

namespace {
constexpr rmt_channel_t KANAAL = RMT_CHANNEL_0;
rmt_item32_t pulsen[42 * 24];
bool gereed = false;

void pinLaag(gpio_num_t pin) {
  gpio_reset_pin(pin);
  gpio_set_level(pin, 0);
  gpio_set_direction(pin, GPIO_MODE_OUTPUT);
}
}

bool initialiseerLedUitvoer37() {
  for (byte pin : LED_GPIO) pinLaag(gpio_num_t(pin));
  rmt_config_t config = RMT_DEFAULT_CONFIG_TX(
      gpio_num_t(LED_GPIO[0]), KANAAL);
  config.clk_div = 2;
  config.mem_block_num = 4;
  config.tx_config.loop_en = false;
  config.tx_config.carrier_en = false;
  config.tx_config.idle_output_en = true;
  config.tx_config.idle_level = RMT_IDLE_LEVEL_LOW;
  esp_err_t fout = rmt_config(&config);
  if (fout == ESP_OK) fout = rmt_driver_install(KANAAL, 0, 0);
  pinLaag(gpio_num_t(LED_GPIO[0]));
  gereed = fout == ESP_OK;
  Serial.printf("LED37 | START=%s\n", esp_err_to_name(fout));
  return gereed;
}

void verstuurLedUitvoer37(const CRGB* kleuren, uint8_t helderheid) {
  if (!gereed || !kleuren) return;
  for (byte z = 0; z < 7; ++z) {
    int puls = 0;
    for (int i = 0; i < ZONE_TEGELS[z] * 6; ++i) {
      const CRGB& kleur = kleuren[ZONE_OFFSET[z] + i];
      const uint8_t grb[3] = {
        uint8_t(uint16_t(kleur.g) * helderheid / 255),
        uint8_t(uint16_t(kleur.r) * helderheid / 255),
        uint8_t(uint16_t(kleur.b) * helderheid / 255)
      };
      for (byte waarde : grb) {
        for (int bit = 7; bit >= 0; --bit) {
          bool een = (waarde >> bit) & 1;
          pulsen[puls].val = 0;
          pulsen[puls].level0 = 1;
          pulsen[puls].duration0 = een ? 32 : 16;
          pulsen[puls].level1 = 0;
          pulsen[puls].duration1 = een ? 18 : 34;
          ++puls;
        }
      }
    }
    const gpio_num_t pin = gpio_num_t(LED_GPIO[z]);
    esp_err_t fout = rmt_set_gpio(KANAAL, RMT_MODE_TX, pin, false);
    if (fout == ESP_OK) fout = rmt_write_items(KANAAL, pulsen, puls, true);
    pinLaag(pin);
    delayMicroseconds(300);
    if (fout != ESP_OK) {
      Serial.printf("LED37 | ZONE=%u | FOUT=%s\n", z + 1, esp_err_to_name(fout));
      return;
    }
  }
}
