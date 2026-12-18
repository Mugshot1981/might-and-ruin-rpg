#define main retained_audio_main
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "attack_audio_test.cpp"
#pragma GCC diagnostic pop
#undef main
static void actual(const char* root,const char* name){
 std::ifstream input(std::string(root)+name,std::ios::binary);assert(input.good());
 const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());put((std::string("/rpg/audio/")+name).c_str(),bytes);
}
static std::vector<int16_t> play(uint8_t skill,uint8_t quality){output.clear();assert(rpg::startSkillSound(skill,quality));task(nullptr);assert(!rpg::audioTestBusy());return output;}
int main(){
 fake_sd::disk().nodes.clear();assert(rpg::sdService().begin());assert(rpg::initializeAudioTest());SD.mkdir("/rpg/audio");taskAllowed=true;level(0,100);
 for(const char* name:{"heal1.wav","heal2.wav","heal3.wav"})actual("sd-assets/dungeon-05/audio/",name);
 for(const char* name:{"sunlance-impact-01.wav","dazzling-light-01.wav"})actual("sd-assets/dawn-media-02/audio/",name);
 for(const char* name:{"sunlance-charge-01.wav","mending-heartbeat-01.wav","dazzling-start-01.wav"})actual("sd-assets/dawn-audio-03/audio/",name);
 actual("sd-assets/dungeon-03/audio/","room1-intro.wav");rpg::loadAttackSounds();
 // The complete supplied explosion exceeds the previous six-second Dawn limit.
 const auto sun1=play(12,3);assert(sun1.size()>200000&&"Sunlance must play the supplied full recording, not its old synthetic tone");
 const auto* sun=rpg::dawnClip(12,0);assert(sun&&sun->frames==146587&&sun1.size()>=sun->frames*2&&sun1.size()<sun->frames*2+256);assert(play(12,3)==sun1);assert(play(12,4)==sun1);
 const auto heal1=play(13,3),heal2=play(13,3),heal3=play(13,3);assert(heal1.size()>100000&&heal2.size()>100000&&heal3.size()>100000);assert(heal1!=heal2&&heal2!=heal3&&heal1!=heal3);assert(play(13,3)==heal1);
 const auto glare1=play(14,3);const auto* glare=rpg::dawnClip(14,0);assert(glare&&glare->frames==86016&&glare1.size()>=glare->frames*2&&glare1.size()<glare->frames*2+256);assert(play(14,3)==glare1);assert(play(14,4)==glare1);
 // Preparation must be the supplied PCM recording, never the old200ms tone.
 for(uint8_t skill=12;skill<=14;++skill){const auto* cue=rpg::dawnCueClip(skill);assert(cue);const auto samples=play(skill,0);assert(samples.size()>=cue->frames*2&&samples.size()<cue->frames*2+256);}
 assert(rpg::dawnCueClip(12)->frames==38322&&rpg::dawnCueClip(13)->frames==9922&&rpg::dawnCueClip(14)->frames==69120);
 // Repeated heartbeat cues never rotate the existing three impact-heal variants.
 assert(play(13,4)==heal2);assert(play(13,4)==heal3);assert(play(13,4)==heal1);
 level(0,0);const auto muted=play(12,0);assert(std::all_of(muted.begin()+1024,muted.end(),[](int16_t v){return v==0;}));level(0,100);
 // Low-priority preparation may not replace either of two important impacts.
 assert(rpg::startSkillSound(12,3));assert(rpg::startSkillSound(14,3));assert(!rpg::startSkillSound(12,0));task(nullptr);assert(!rpg::audioTestBusy());
 assert(rpg::startNarrationSound(1));assert(rpg::startSkillSound(12,3));assert(rpg::startSkillSound(13,3));assert(rpg::narrationSoundPlaying());task(nullptr);assert(!rpg::narrationSoundPlaying());
 for(const char* name:{"heal1.wav","heal2.wav","heal3.wav","sunlance-impact-01.wav","dazzling-light-01.wav"})SD.remove((std::string("/rpg/audio/")+name).c_str());
 for(const char* name:{"sunlance-charge-01.wav","mending-heartbeat-01.wav","dazzling-start-01.wav"})SD.remove((std::string("/rpg/audio/")+name).c_str());
 rpg::loadAttackSounds();for(uint8_t skill=12;skill<=14;++skill){assert(!rpg::startSkillSound(skill,0));assert(!rpg::startSkillSound(skill,3));assert(!rpg::audioTestBusy());}
 std::cout<<"Dawnweaver audio: all8actual WAVs, real Swoosh/450msWater/Shimmers cues, unchanged complete impacts, no crit beeps/tone fallback, rotating heals, mute and priority/narrator protection passed\n";
}
