#define main retained_audio_main
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "attack_audio_test.cpp"
#pragma GCC diagnostic pop
#undef main
static void realFile(const char* name){
 std::ifstream input(std::string("sd-assets/dungeon-03/audio/")+name,std::ios::binary);assert(input.good());
 const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());
 put((std::string("/rpg/audio/")+name).c_str(),bytes);
}
int main(){
 fake_sd::disk().nodes.clear();assert(rpg::sdService().begin());assert(rpg::initializeAudioTest());SD.mkdir("/rpg/audio");taskAllowed=true;level(0,100);
 for(int i=1;i<=5;++i)put(("/rpg/audio/sword_attack"+std::to_string(i)+".wav").c_str(),wave(1000+i*50));
 for(const char* name:{"room1-intro.wav","room1-detected.wav","room1-guardian.wav","room1-cart.wav","battle-assault-06.wav"})realFile(name);
 for(int i=1;i<=13;++i){char name[40];snprintf(name,sizeof(name),"insect_chirp_%02d.wav",i);realFile(name);}
 rpg::loadAttackSounds();
 assert(rpg::narrationClip(1)&&rpg::narrationClip(1)->frames==624384);
 for(uint8_t cue=1;cue<=4;++cue){
  const auto* clip=rpg::narrationClip(cue);assert(clip&&clip->frames>22050*4);
  output.clear();assert(rpg::startNarrationSound(cue));assert(rpg::narrationSoundPlaying());
  assert(rpg::startAttackSound(false,0,0));task(nullptr);
  assert(!rpg::narrationSoundPlaying()&&rpg::narrationSoundPositionMs()>=clip->frames*1000/22050);
  assert(output.size()>=clip->frames*2);
 }
 assert(rpg::battleMusicClip()&&rpg::battleMusicClip()->frames==573300);
 for(int i=0;i<13;++i)assert(rpg::insectClip(i));
 // Repeated random bytes still produce a different consecutive insect variant.
 output.clear();assert(rpg::startInsectAttackSound(2,0));const auto first=rpg::lastInsectSound();task(nullptr);
 assert(output.size()>(rpg::insectClip(first)->frames+7000)*2);
 output.clear();assert(rpg::startInsectAttackSound(2,0));assert(rpg::lastInsectSound()!=first);task(nullptr);
 assert(rpg::startNarrationSound(1));rpg::stopNarrationSound();assert(!rpg::narrationSoundPlaying());task(nullptr);
 level(100,100);stopLoops=true;output.clear();rpg::updateAmbiencePlayback(true,true);task(nullptr);stopLoops=false;
 assert(rpg::ambienceLoopCount()>=2&&!rpg::audioTestBusy());
 // Missing long clips do not become dangling voices or block ordinary attacks.
 SD.remove("/rpg/audio/room1-intro.wav");rpg::loadAttackSounds();assert(!rpg::narrationClip(1));assert(!rpg::startNarrationSound(1));
 assert(rpg::startAttackSound(false,0,0));task(nullptr);
 std::cout<<"Dungeon audio: real long narration, protected voice/progress/cancel, Assault6 loop,13 insect variants and sequential attack fallback passed\n";
}
