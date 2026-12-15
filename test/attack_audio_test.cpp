#include "audio_test.h"
#include <Arduino.h>
#include "attack_audio.h"
#include "sd_service.h"
#include "driver/i2s.h"
#include <SD.h>
#include <cassert>
#include <iostream>
#include <vector>
#include <fstream>
FakeSD SD;FakeSerial Serial;
static void(*task)(void*)=nullptr;static std::vector<int16_t> output;static bool inject=false,readFailure=false,stopLoops=false,taskAllowed=true;static int tasks=0,writes=0;
int i2s_driver_install(int,const i2s_config_t* c,int,void*){assert(c->sample_rate==22050&&c->bits_per_sample==16);assert(c->dma_buf_count*c->dma_buf_len<=882);return ESP_OK;}
int i2s_set_pin(int,const i2s_pin_config_t* p){assert(p->bck_io_num==14&&p->ws_io_num==15&&p->data_out_num==21);return ESP_OK;}
int i2s_driver_uninstall(int){return ESP_OK;}
int i2s_zero_dma_buffer(int){return ESP_OK;}
int i2s_write(int,const void* bytes,size_t length,size_t* written,uint32_t){
 const auto* samples=static_cast<const int16_t*>(bytes);output.insert(output.end(),samples,samples+length/2);*written=length;++writes;
 if(inject){inject=false;assert(rpg::startAttackSound(false,1,3));}
 if(readFailure)fake_sd::disk().failRead=true;
 if(stopLoops&&rpg::ambienceLoopCount()>=2)rpg::updateAmbiencePlayback(false);
 rpg::updateAttackAudio();return ESP_OK;
}
int xTaskCreatePinnedToCore(void(*fn)(void*),const char*,uint32_t,void*,int,void*,int){task=fn;++tasks;return taskAllowed?1:0;}
void vTaskDelay(uint32_t){rpg::updateAttackAudio();}
void vTaskDelete(void*){}
void u16(std::string& s,uint16_t v){s+=char(v);s+=char(v>>8);}
void u32(std::string& s,uint32_t v){u16(s,uint16_t(v));u16(s,uint16_t(v>>16));}
std::string wave(int value,int frames=7000,bool junk=false){
 std::string body="WAVE";if(junk){body+="JUNK";u32(body,3);body+="abc";body+=char(0);}
 body+="fmt ";u32(body,16);u16(body,1);u16(body,1);u32(body,22050);u32(body,44100);u16(body,2);u16(body,16);
 body+="data";u32(body,frames*2);for(int i=0;i<frames;++i)u16(body,uint16_t(value));
 std::string result="RIFF";u32(result,uint32_t(body.size()));return result+body;
}
void put(const char* path,const std::string& bytes){auto f=SD.open(path,FILE_WRITE);f.write(reinterpret_cast<const uint8_t*>(bytes.data()),bytes.size());f.close();}
void level(int bg,int fx){const auto s=rpg::audioVolumes();assert(rpg::setAudioVolumes(bg,fx,s.revision));}
int main(int argc,char** argv){
 assert(rpg::sdService().begin());assert(rpg::sdService().mkdir("/rpg","audio")==rpg::SdError::Ok);assert(rpg::initializeAudioTest());
 assert(rpg::audioVolumes().ambience==25&&rpg::audioVolumes().effects==75);level(0,100);
 for(int i=1;i<=5;++i){const auto path="/rpg/audio/sword_attack"+std::to_string(i)+".wav";put(path.c_str(),wave(i*1000,7000,i==3));}
 put("/rpg/audio/faultline1.wav",wave(-2500));put("/rpg/audio/dungeon_ambience_01.wav",wave(1000,10000));assert(rpg::loadAttackSounds()==6&&rpg::ambienceClip());
 assert(rpg::startAttackSound(false,2,3));task(nullptr);assert(!rpg::audioTestBusy()&&output.size()>=14000&&output.size()<14256);
 for(size_t i=512;i<14000;i+=2)assert(output[i]==3000&&output[i+1]==3000);
 output.clear();assert(rpg::startAttackSound(true,0,3));const int before=tasks;inject=true;task(nullptr);
 assert(tasks==before&&!rpg::audioTestBusy());bool mixed=false;for(int sample:output)if(sample==-500)mixed=true;assert(mixed);
 output.clear();assert(rpg::startAttackSound(true,0,4));task(nullptr);for(size_t i=0;i<output.size();i+=2)assert(output[i]==output[i+1]);
 output.clear();readFailure=true;assert(rpg::startAttackSound(false,0,3));task(nullptr);assert(!rpg::audioTestBusy()&&output.size()<14000&&rpg::audioReadErrors()>0);readFailure=false;fake_sd::disk().failRead=false;
 // A failed new file does not corrupt another active effect channel.
 output.clear();assert(rpg::startAttackSound(false,0,3));SD.remove("/rpg/audio/faultline1.wav");assert(!rpg::startAttackSound(true,0,3));task(nullptr);assert(!rpg::audioTestBusy()&&output.size()>=14000);
 output.clear();level(100,100);rpg::updateAmbiencePlayback(true);assert(rpg::audioAmbiencePlaying());stopLoops=true;inject=true;task(nullptr);stopLoops=false;
 assert(rpg::ambienceLoopCount()>=2&&!rpg::audioAmbiencePlaying()&&!rpg::audioTestBusy());
 // Verify a head/tail ramp repeats without the hard reset of a plain seek-to-zero.
 SD.remove("/rpg/audio/dungeon_ambience_01.wav");auto ramp=wave(0,10000);
 for(int i=0;i<10000;++i){const int16_t value=int16_t(-1200+i*2400/9999);ramp[44+i*2]=char(value);ramp[45+i*2]=char(uint16_t(value)>>8);}
 put("/rpg/audio/dungeon_ambience_01.wav",ramp);rpg::loadAttackSounds();output.clear();level(100,0);stopLoops=true;rpg::updateAmbiencePlayback(true);task(nullptr);stopLoops=false;
 int jump=0;for(size_t i=2;i<output.size();i+=2)jump=std::max(jump,std::abs(int(output[i])-output[i-2]));assert(jump<50);
 // Read all six exact delivered SD effects with the production PCM reader and mixer.
 fake_sd::disk().nodes.clear();assert(rpg::sdService().begin());SD.mkdir("/rpg/audio");
 const char* names[]={"sword_attack1.wav","sword_attack2.wav","sword_attack3.wav","sword_attack4.wav","sword_attack5.wav","faultline1.wav"};
 for(const auto* name:names){std::ifstream input(std::string("sd-assets/brakk-02/audio/")+name,std::ios::binary);assert(input.good());const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());put((std::string("/rpg/audio/")+name).c_str(),bytes);}
 if(argc>1){std::ifstream input(argv[1],std::ios::binary);assert(input.good());const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());put("/rpg/audio/dungeon_ambience_01.wav",bytes);}
 assert(rpg::loadAttackSounds()==6);level(0,100);
 for(int i=0;i<6;++i){output.clear();const auto* clip=rpg::attackClip(i==5,uint8_t(i));assert(clip);assert(rpg::startAttackSound(i==5,uint8_t(i),3));task(nullptr);assert(output.size()>=clip->frames*2&&output.size()<clip->frames*2+256&&!rpg::audioTestBusy());}
 if(argc>1){output.clear();level(25,75);stopLoops=true;rpg::updateAmbiencePlayback(true);task(nullptr);stopLoops=false;assert(rpg::ambienceLoopCount()>=2&&rpg::audioUnderruns()==0);}
 // Real Breach export stays separate from Faultline, sword variants and ambience.
 put("/rpg/audio/dungeon_ambience_01.wav",ramp);
 {std::ifstream input("sd-assets/brakk-breach-audio-01/audio/breach1.wav",std::ios::binary);assert(input.good());const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());put("/rpg/audio/breach1.wav",bytes);}
 assert(rpg::loadAttackSounds()==7);assert(rpg::ambienceClip());
 const auto* breach=rpg::attackClip(false,0,true);assert(breach&&std::string(breach->path)=="/rpg/audio/breach1.wav"&&breach->frames==36337);
 assert(std::string(rpg::attackClip(true,0)->path)=="/rpg/audio/faultline1.wav");assert(std::string(rpg::attackClip(false,0)->path)=="/rpg/audio/sword_attack1.wav");
 output.clear();level(0,100);assert(rpg::startAttackSound(false,0,0,true));task(nullptr);assert(output.size()>=breach->frames*2&&output.size()<breach->frames*2+256&&!rpg::audioTestBusy());
 assert(SD.remove("/rpg/audio/breach1.wav"));assert(rpg::loadAttackSounds()==6);assert(!rpg::attackClip(false,0,true));assert(!rpg::startAttackSound(false,0,0,true));assert(rpg::attackClip(true,0)&&rpg::ambienceClip());
 // Reject unsupported format, truncated RIFF, excessive FX duration, missing and malformed chunks.
 fake_sd::disk().nodes.clear();assert(rpg::sdService().begin());SD.mkdir("/rpg/audio");
 auto bad=wave(1000);bad[20]=3;put("/rpg/audio/sword_attack1.wav",bad);bad=wave(1000);bad.resize(bad.size()-1);put("/rpg/audio/sword_attack2.wav",bad);
 put("/rpg/audio/sword_attack3.wav",wave(1000,90000));put("/rpg/audio/sword_attack4.wav",wave(1000,0));put("/rpg/audio/sword_attack5.wav","RIFF1234WAVEdata");assert(rpg::loadAttackSounds()==0&&!rpg::ambienceClip());
 assert(!rpg::startAttackSound(false,0,3));assert(rpg::startAudioTest());task(nullptr);taskAllowed=false;assert(!rpg::startAudioTest()&&!rpg::audioTestBusy());
 assert(writes>0);std::cout<<"SD mixer: exact FX files, simultaneous effects, repeated ambience, stopping, stereo, crit, bounded queues, invalid/missing/truncated files and read failure passed\n";
}
