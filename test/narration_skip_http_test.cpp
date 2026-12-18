#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
const char* skipPath="/api/dungeon/narration/skip";
Args skipRequest(){return {{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"narration",std::to_string(number(object(dungeon(),"narration"),"id"))}};}
void skipStory(const char* label){
 refresh();const auto q=object(dungeon(),"interaction");assert(field(q,"kind")=="notice"&&yes(q,"single"));save(label);
 const auto ap=number(combat(),"ap"),hp=number(hero(),"hp"),food=number(dungeon(),"food");const auto inventory=object(combat(),"inventory");
 auto request=action("world-choice");request["actor"]=std::to_string(number(q,"actor"));request["interaction"]=std::to_string(number(q,"id"));request["yes"]="1";
 assert(call(HTTP_POST,"/api/combat/action",request,keys[1]).status==403);
 assert(call(HTTP_POST,"/api/combat/action",request,keys[0]).status==200);refresh();
 assert(number(combat(),"ap")==ap&&number(hero(),"hp")==hp&&number(dungeon(),"food")==food&&object(combat(),"inventory")==inventory);
 assert(call(HTTP_POST,"/api/combat/action",request,keys[0]).status==409);refresh();save((std::string(label)+"-after").c_str());
}
void skip(uint8_t cue){
 for(int n=0;n<40&&dungeon().find("\"narration\":null")!=std::string::npos;++n){testClock()+=50;refresh();}
 refresh();const auto speech=object(dungeon(),"narration");assert(number(speech,"cue")==cue&&rpg::narrationSoundPlaying());save((".cue"+std::to_string(cue)).c_str());
 const auto before=object(combat(),"inventory");const auto food=number(dungeon(),"food");auto request=skipRequest();
 const auto result=call(HTTP_POST,skipPath,request,keys[0]);
 if(result.status!=200)std::cerr<<"skip cue"<<unsigned(cue)<<": "<<result.status<<" "<<result.body<<"\n";
 assert(result.status==200&&!rpg::narrationSoundPlaying());refresh();
 assert(dungeon().find("\"narration\":null")!=std::string::npos);assert(object(combat(),"inventory")==before&&number(dungeon(),"food")==food);
 save((".after"+std::to_string(cue)).c_str());assert(call(HTTP_POST,skipPath,request,keys[0]).status==409);refresh();
 for(int n=0;n<3;++n){refresh();}
 assert(dungeon().find("\"narration\":null")!=std::string::npos);
}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 rpg::fakeNarrationAvailable=true;for(auto& frames:rpg::fakeNarrationFrames)frames=30*22050;
 assert(call(HTTP_POST,"/api/dungeon/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"heroes","1"}},keys[0]).status==200);refresh();placeRoom();
 auto request=skipRequest();const auto ap=number(combat(),"ap"),hp=number(hero(),"hp"),actor=number(combat(),"active");
 assert(call(HTTP_POST,skipPath,request,keys[1]).status==403);
 assert(call(HTTP_POST,skipPath,request,keys[0],false).status==403);
 for(const char* fieldName:{"boot","generation","revision","narration"}){auto old=request;old[fieldName]=std::string(fieldName)=="boot"?"old":std::to_string(number(state,fieldName==std::string("generation")?"generation":"uptime")+10000);assert(call(HTTP_POST,skipPath,old,keys[0]).status==409);}
 auto malformed=request;malformed["narration"]="0";assert(call(HTTP_POST,skipPath,malformed,keys[0]).status==400);refresh();assert(number(object(dungeon(),"narration"),"cue")==1&&rpg::narrationSoundPlaying());
 skip(1);assert(number(combat(),"ap")==ap&&number(hero(),"hp")==hp&&number(combat(),"active")==actor&&!yes(dungeon(),"busy"));
 // Trigger discovery through the real cart question and preserve post-speech music.
 reach(rpg::dungeonRoom(0).tile(14));choose(true);assert(!rpg::fakeBattleMusic);skip(2);assert(rpg::fakeBattleMusic);
 // Let the real Worker call a Guardian after the hero's reaction turn.
 for(int n=0;n<100&&dungeon().find("\"narration\":null")!=std::string::npos;++n){
  refresh();if(dungeon().find("\"narration\":{")!=std::string::npos)break;
  if(combat().find("\"pending\":{")!=std::string::npos){const auto p=object(combat(),"pending");put(number(p,"tile")-1,number(unit(number(p,"actor")),"patternId"),number(p,"facing"));}
  else if(number(combat(),"active")==1&&field(combat(),"block")=="none"&&object(combat(),"skills").find("\"intent\":null")!=std::string::npos)act("end-turn");
  testClock()+=700;
 }
 skip(3);settle();fight();assert(yes(dungeon(),"exploring"));
 const auto& room=rpg::dungeonRoom(0);for(int n=0;n<40&&!yes(dungeon(),"canInvestigate");++n)walkToward(room.tile(14));
 if(dungeon().find("\"interaction\":null")!=std::string::npos){walkToward(room.tile(17));reach(room.tile(14));}choose(true);
 assert(yes(dungeon(),"cartClaimed")&&number(dungeon(),"food")==1);skip(4);assert(number(dungeon(),"food")==1&&object(combat(),"inventory").find("23")!=std::string::npos);
 // A stale skip for a previous narration cannot cancel a later one.
 assert(call(HTTP_POST,skipPath,request,keys[0]).status==409);
 // Carry this same run into room2: story acknowledgement is distinct from a
 // table search and never performs a search or spends another AP.
 reach(room.exit);settle();choose(true);for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();placeRoom();
 skipStory(".room2-intro");settle();fight();reach(rpg::dungeonRoom(1).tile(12));settle();
 assert(field(object(dungeon(),"interaction"),"kind")=="table-a");save(".room2-search");choose(true);skipStory(".room2-food");
 settle();assert(field(object(dungeon(),"interaction"),"kind")=="table-b");choose(true);skipStory(".room2-rope");assert(yes(dungeon(),"rope"));
 std::cout<<"Narration skip HTTP: all room1 speech and room2 intro/food/rope stories, once-only cancellation/acknowledgement, unchanged AP/HP/rewards, discovery music/Guardian flow and request guards passed\n";
}
