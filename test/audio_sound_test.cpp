#include "audio_test.h"
#include <Arduino.h>
#include "driver/i2s.h"
#include <SD.h>
FakeSD SD;FakeSerial Serial;
#include <cassert>
#include <vector>
#include <iostream>
#include <cstdlib>
static void(*task)(void*)=nullptr;static std::vector<int16_t> samples;static bool taskAllowed=true;
int i2s_driver_install(int,const i2s_config_t* c,int,void*){assert(c->sample_rate==22050&&c->bits_per_sample==16);return ESP_OK;}
int i2s_set_pin(int,const i2s_pin_config_t* p){assert(p->bck_io_num==14&&p->ws_io_num==15&&p->data_out_num==21);return ESP_OK;}
int i2s_driver_uninstall(int){return ESP_OK;}
int i2s_zero_dma_buffer(int){return ESP_OK;}
int i2s_write(int,const void* bytes,size_t length,size_t* written,uint32_t){const auto* first=static_cast<const int16_t*>(bytes);samples.insert(samples.end(),first,first+length/2);*written=length;return ESP_OK;}
int xTaskCreatePinnedToCore(void(*fn)(void*),const char*,uint32_t,void*,int,void*,int){task=fn;return taskAllowed?1:0;}
void vTaskDelay(uint32_t){}
void vTaskDelete(void*){}
int main(){
 assert(!rpg::startSkillSound(1,3));assert(rpg::initializeAudioTest());
 assert(rpg::startSkillSound(1,3)&&rpg::audioTestBusy());assert(!rpg::startSkillSound(5,0));task(nullptr);assert(!rpg::audioTestBusy());
 assert(samples.size()>=8820&&samples.size()<9076);for(size_t i=0;i<samples.size();i+=2){assert(samples[i]==samples[i+1]);assert(std::abs(int(samples[i]))<=1000);}
 const auto first=samples;samples.clear();assert(rpg::startSkillSound(5,0));task(nullptr);assert(samples!=first);
 taskAllowed=false;assert(!rpg::startAudioTest()&&!rpg::audioTestBusy());
 std::cout<<"Audio host check: existing pins/rate, stereo buffers, bounded volume, distinct cues and task failure passed\n";
}
