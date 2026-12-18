#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 rpg::fakeNarrationAvailable=true;
 Args start={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"}};
 assert(call(HTTP_POST,"/api/dungeon/start",start,keys[0]).status==200);refresh();placeRoom();save(".intro");
 auto speech=object(dungeon(),"narration");assert(number(speech,"cue")==1&&yes(dungeon(),"busy"));assert(field(speech,"text").find("battered cart")!=std::string::npos);
 const auto ap=number(combat(),"ap");assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==409);refresh();assert(number(combat(),"ap")==ap);
 const auto id=number(speech,"id");for(int n=0;n<4;++n)refresh();assert(number(object(dungeon(),"narration"),"id")==id);
 testClock()+=1000;refresh();testClock()+=50;refresh();assert(dungeon().find("\"narration\":null")!=std::string::npos);save(".ready");
 reach(rpg::dungeonRoom(0).tile(14));choose(true);save(".detected");assert(number(object(dungeon(),"narration"),"cue")==2&&!rpg::fakeBattleMusic);
 testClock()+=1000;refresh();testClock()+=50;refresh();assert(rpg::fakeBattleMusic);save(".battle");
 std::cout<<"Dungeon narration HTTP: real intro/detection cues, once-only playback identity, blocked AP actions, subtitles and post-speech battle-music order passed\n";return 0;
}
