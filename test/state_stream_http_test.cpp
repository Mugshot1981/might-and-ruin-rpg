// Regression: a complete state must not require one contiguous 26KB+ String.
#define main retainedDungeonWorldMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
void freshStart(uint8_t heroes){
 Args request={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes",std::to_string(heroes)}};
 const auto result=call(HTTP_POST,"/api/dungeon/start",request,keys[0]);assert(result.status==200);for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();placeRoom();
}
void eightUnitParty(){
 freshStart(4);reach(rpg::dungeonRoom(0).tile(14));choose(true);
 for(int n=0;n<160&&units().size()<8;++n){
  refresh();assert(field(combat(),"phase")=="playing");
  if(dungeon().find("\"expected\":{")!=std::string::npos){const auto p=object(dungeon(),"expected");save(".numbered-placement");put(number(p,"tile")-1,number(p,"pattern"),number(p,"facing"));refresh();continue;}
  if(combat().find("\"pending\":{")!=std::string::npos){const auto p=object(combat(),"pending");put(number(p,"tile")-1,number(unit(number(p,"actor")),"patternId"),number(p,"facing"));refresh();continue;}
  const auto k=object(combat(),"skills");if(k.find("\"motion\":{")!=std::string::npos){const auto m=object(k,"motion");put(number(m,"tile")-1,number(unit(number(m,"actor")),"patternId"),number(m,"facing"));refresh();continue;}
  const int actor=number(combat(),"active");if(actor>=1&&actor<=4&&field(combat(),"block")=="none"&&k.find("\"intent\":null")!=std::string::npos)act("end-turn",{{"actor",std::to_string(actor)}});
  testClock()+=700;refresh();
 }
 if(units().size()!=8){save(".party-failure");std::cerr<<"actors="<<units().size()<<" active="<<number(combat(),"active")<<" block="<<field(combat(),"block")<<"\n";}assert(units().size()==8);int alive=0;for(const auto& u:units())if(number(u,"hp"))++alive;assert(alive>=8);save(".party");
}
}
namespace {
void completeWithSmallBuffer(const char* label,const Args& args={}){
  // Warm the same engine tick, then compare identical snapshots at fixed time.
  call(HTTP_GET,"/api/state",args,keys[0]);
  const auto full=call(HTTP_GET,"/api/state",args,keys[0]);
  assert(full.status==200);
  testStringLimit()=4096;testStringPeak()=testStringFailures()=0;
  const auto limited=call(HTTP_GET,"/api/state",args,keys[0]);
  const auto failures=testStringFailures(),peak=testStringPeak();testStringLimit()=0;
  if(limited.body!=full.body){std::cerr<<label<<": state truncated/changed: "<<limited.body.size()<<" of "<<full.body.size()<<" bytes; failed growth="<<failures<<"\n";}
  assert(limited.status==200&&limited.body==full.body);
  assert(failures==0&&peak<=4096);
  assert(limited.headers.at("Transfer-Encoding")=="chunked"&&limited.terminators==1);
  assert(limited.headers.at("Cache-Control")=="no-store");
  assert(limited.chunks.size()>2&&limited.chunks.back()==0);
  for(size_t n=0;n+1<limited.chunks.size();++n)assert(limited.chunks[n]>0&&limited.chunks[n]<=4096);
  state=limited.body;save((std::string(".")+label).c_str());
  std::cout<<label<<": "<<limited.body.size()<<" bytes, peak String "<<peak<<", "<<limited.chunks.size()-1<<" data chunks\n";
}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 assert(call(HTTP_POST,"/api/audio/volume",{{"boot",boot},{"ambience","0"},{"effects","0"},{"version",std::to_string(rpg::fakeVolumes.revision)}},keys[0]).status==200);
 completeWithSmallBuffer("setup");
 rpg::fakeNarrationAvailable=true;
 for(uint8_t heroes=1;heroes<=4;++heroes){
  freshStart(heroes);assert(rpg::fakeVolumes.ambience==0&&rpg::fakeVolumes.effects==0);
  assert(number(object(dungeon(),"narration"),"cue")==1);
  completeWithSmallBuffer(("intro"+std::to_string(heroes)).c_str());
  testClock()+=1100;refresh();testClock()+=50;refresh();
  completeWithSmallBuffer(("ready"+std::to_string(heroes)).c_str());
  for(uint8_t h=1;h<=heroes;++h)completeWithSmallBuffer(("inspect"+std::to_string(heroes)+"-"+std::to_string(h)).c_str(),{{"hero",std::to_string(h)}});
 }
 rpg::fakeNarrationAvailable=false;eightUnitParty();completeWithSmallBuffer("eight-units");
 // If even the small reserved buffer cannot be obtained, fail before a 200
 // response starts; never send a partial successful JSON document.
 testStringLimit()=2048;const auto unavailable=call(HTTP_GET,"/api/state",{},keys[0]);testStringLimit()=0;
 assert(unavailable.status==503&&unavailable.body.find("\"ok\":false")!=std::string::npos&&unavailable.chunks.empty());
 state=unavailable.body;save(".unavailable");
 std::cout<<"State stream HTTP: muted one-hero Worker/intro, 1-4 heroes/owned inspection, eight units, complete chunks and pre-header allocation failure passed\n";
}
