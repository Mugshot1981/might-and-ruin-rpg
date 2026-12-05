#include "audio_test.h"
#include <Arduino.h>
#include "driver/i2s.h"
#include "freertos/task.h"
#include <math.h>

namespace rpg {
namespace {
bool ready=false,busy=false;
portMUX_TYPE audioMux=portMUX_INITIALIZER_UNLOCKED;
constexpr uint32_t RATE=22050;
constexpr uint32_t FRAMES=RATE/5;

void toneTask(void*) {
  int16_t samples[256*2];
  bool ok=true;
  for(uint32_t start=0;start<FRAMES && ok;start+=256) {
    const uint32_t count=FRAMES-start<256 ? FRAMES-start : 256;
    for(uint32_t i=0;i<count;++i) {
      const uint32_t position=start+i;
      const float edge=position<220 ? float(position)/220.0f :
        FRAMES-position<220 ? float(FRAMES-position)/220.0f : 1.0f;
      const int16_t value=int16_t(1000.0f*edge*sinf(6.28318530718f*660.0f*position/RATE));
      samples[2*i]=value; samples[2*i+1]=value;
    }
    size_t written=0;
    const size_t bytes=count*2*sizeof(int16_t);
    ok=i2s_write(I2S_NUM_0,samples,bytes,&written,pdMS_TO_TICKS(1000))==ESP_OK && written==bytes;
  }
  // Keep the queued samples alive until playback has completed.
  vTaskDelay(pdMS_TO_TICKS(500));
  i2s_zero_dma_buffer(I2S_NUM_0);
  portENTER_CRITICAL(&audioMux);
  busy=false;
  portEXIT_CRITICAL(&audioMux);
  vTaskDelete(nullptr);
}
}

bool initializeAudioTest() {
  i2s_config_t config={};
  config.mode=static_cast<i2s_mode_t>(I2S_MODE_MASTER|I2S_MODE_TX);
  config.sample_rate=RATE;
  config.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
  config.channel_format=I2S_CHANNEL_FMT_RIGHT_LEFT;
  config.communication_format=I2S_COMM_FORMAT_STAND_I2S;
  config.intr_alloc_flags=ESP_INTR_FLAG_LEVEL1;
  config.dma_buf_count=16; config.dma_buf_len=512;
  config.use_apll=false; config.tx_desc_auto_clear=true; config.fixed_mclk=0;
  if(i2s_driver_install(I2S_NUM_0,&config,0,nullptr)!=ESP_OK) return false;
  i2s_pin_config_t pins={};
  pins.mck_io_num=I2S_PIN_NO_CHANGE;
  pins.bck_io_num=14; pins.ws_io_num=15; pins.data_out_num=21;
  pins.data_in_num=I2S_PIN_NO_CHANGE;
  if(i2s_set_pin(I2S_NUM_0,&pins)!=ESP_OK) {
    i2s_driver_uninstall(I2S_NUM_0); return false;
  }
  i2s_zero_dma_buffer(I2S_NUM_0);
  ready=true;
  return true;
}
bool audioTestReady() { return ready; }
bool audioTestBusy() {
  portENTER_CRITICAL(&audioMux);
  const bool result=busy;
  portEXIT_CRITICAL(&audioMux);
  return result;
}
bool startAudioTest() {
  if(!ready) return false;
  portENTER_CRITICAL(&audioMux);
  const bool canStart=!busy;
  if(canStart) busy=true;
  portEXIT_CRITICAL(&audioMux);
  if(!canStart) return false;
  if(xTaskCreatePinnedToCore(toneTask,"rpg-tone",4096,nullptr,2,nullptr,0)==pdPASS) return true;
  portENTER_CRITICAL(&audioMux);
  busy=false;
  portEXIT_CRITICAL(&audioMux);
  return false;
}
}
