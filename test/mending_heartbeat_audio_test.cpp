#define main retained_audio_main
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "attack_audio_test.cpp"
#pragma GCC diagnostic pop
#undef main
static std::vector<int16_t> playMending(uint8_t quality,uint8_t variant=0){output.clear();assert(rpg::startSkillSound(13,quality,variant));task(nullptr);assert(!rpg::audioTestBusy());return output;}
int main(){
 fake_sd::disk().nodes.clear();assert(rpg::sdService().begin());assert(rpg::initializeAudioTest());SD.mkdir("/rpg/audio");taskAllowed=true;level(0,100);
 put("/rpg/audio/mending-heartbeat-01.wav",wave(1000,9922));
 for(int i=1;i<=3;++i)put(("/rpg/audio/heal"+std::to_string(i)+".wav").c_str(),wave(i*2000,11025));
 std::ifstream input("sd-assets/skill-input-05/audio/mending-heartbeat-02.wav",std::ios::binary);assert(input.good());
 const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());put("/rpg/audio/mending-heartbeat-02.wav",bytes);rpg::loadAttackSounds();
 const auto* old=rpg::dawnCueClip(13);const auto* beat=rpg::dawnCueClip(13,1);assert(old&&beat&&old!=beat);
 assert(old->frames==9922&&beat->frames==12348&&beat->prefixFrames==512);
 assert(std::string(old->path)=="/rpg/audio/mending-heartbeat-01.wav"&&std::string(beat->path)=="/rpg/audio/mending-heartbeat-02.wav");
 const auto heart1=playMending(0,1),heart2=playMending(0,1),third=playMending(0);
 assert(heart1==heart2&&heart1!=third&&heart1.size()>=24696&&heart1.size()<24952);
 assert(std::any_of(heart1.begin(),heart1.end(),[](int16_t sample){return sample!=0;}));
 const auto heal1=playMending(3),heal2=playMending(3),heal3=playMending(3);assert(heal1!=heal2&&heal2!=heal3&&heal1!=heal3);playMending(0,1);assert(playMending(4)==heal1);
 level(0,0);const auto muted=playMending(0,1);assert(std::all_of(muted.begin()+1024,muted.end(),[](int16_t sample){return sample==0;}));level(0,100);
 assert(rpg::startSkillSound(13,3));assert(rpg::startSkillSound(13,3));assert(!rpg::startSkillSound(13,0,1));task(nullptr);
 assert(!rpg::dawnCueClip(12,1)&&!rpg::dawnCueClip(14,1)&&!rpg::dawnCueClip(13,2));
 SD.remove("/rpg/audio/mending-heartbeat-02.wav");rpg::loadAttackSounds();assert(!rpg::startSkillSound(13,0,1));assert(rpg::startSkillSound(13,0));task(nullptr);
 std::cout<<"Mending heartbeat: actual supplied PCM excerpt, bounded prefix/stream, separate old third pulse, unchanged heal rotation, mute/priority and missing-file silence passed\n";
}
