#include "phone_fixture.h"
#include "combat_profile.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
 assert(rpg::startPhoneService());const auto initial=call(HTTP_GET,"/api/state");const auto boot=field(initial.body,"boot");
 assert(initial.body.find("\"brakkTrial\":{\"enabled\":true")!=std::string::npos);
 Args start={{"boot",boot},{"generation","0"},{"practice","0"},{"raiderHp","40"}};
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==409);
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 auto put=[](int t,int p,int f){tiles[t].match.kind=rpg::MatchKind::Known;tiles[t].match.patternId=p;tiles[t].match.facing=f;};
 put(18,1,rpg::combatDirection(rpg::trialGeometry(),18,22));put(22,10,rpg::combatDirection(rpg::trialGeometry(),22,18));
 put(0,3,0);assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==409);
 assert(call(HTTP_GET,"/api/state").body.find("\"controllers\":0")!=std::string::npos);tiles[0].match=rpg::PatternMatch();
 auto setup=call(HTTP_GET,"/api/state",{},keys[0]).body;if(argc>1)std::ofstream(std::string(argv[1])+".setup")<<setup;
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[0],false).status==403);
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[0]).status==200);
 assert(call(HTTP_POST,"/api/brakk/start",start,keys[1]).status!=200);
 auto state=call(HTTP_GET,"/api/state",{},keys[0]).body;
 for(int n=0;n<12&&number(state.substr(state.find("\"combat\":")),"active")!=1;++n){testClock()+=700;state=call(HTTP_GET,"/api/state",{},keys[0]).body;}
 assert(number(state.substr(state.find("\"combat\":")),"active")==1);
 assert(state.find("\"heroCount\":1")!=std::string::npos&&state.find("\"scenario\":\"brakk-trial-01\"")!=std::string::npos);
 assert(state.find("\"name\":\"Raider\"")!=std::string::npos&&state.find("\"maxHp\":80")!=std::string::npos);
 assert(state.find("\"armor\":40,\"ward\":10")!=std::string::npos);
 assert(state.find("\"name\":\"Weapon Strike\"")!=std::string::npos&&state.find("\"id\":10,\"name\":\"Faultline\"")!=std::string::npos);
 if(argc>1)std::ofstream(argv[1])<<state;
 const auto generation=number(state,"generation");
 auto action=[&](const char* command,const std::string& current){return Args{{"boot",boot},{"generation",std::to_string(generation)},{"revision",std::to_string(number(current.substr(current.find("\"combat\":")),"revision"))},{"actor","1"},{"action",command}};};
 auto preview=action("skill-preview",state);preview["skill"]="10";
 assert(call(HTTP_POST,"/api/combat/action",preview,keys[0]).status==200);
 auto timing=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(timing.find("\"phase\":\"timing\"")!=std::string::npos);
 if(argc>1)std::ofstream(std::string(argv[1])+".timing")<<timing;
 const auto combatBefore=number(timing.substr(timing.find("\"combat\":")),"revision");
 assert(call(HTTP_POST,"/api/audio/volume",{{"boot",boot},{"version","1"},{"ambience","0"},{"effects","75"}},keys[0]).status==200);
 const auto afterVolume=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(number(afterVolume.substr(afterVolume.find("\"combat\":")),"revision")==combatBefore);
 const auto occurs=number(timing.substr(timing.find("\"skills\":")),"starts")+380;
 testClock()=occurs;auto hit=action("skill-hit",timing);hit["occurred"]=std::to_string(occurs);
 assert(call(HTTP_POST,"/api/combat/action",hit,keys[0]).status==200);
 auto after=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(rpg::lastAttackWasFaultline&&!rpg::lastAttackWasBreach);
 assert(after.find("\"hp\":23")!=std::string::npos&&after.find("\"amount\":17")!=std::string::npos);
 if(argc>1)std::ofstream(std::string(argv[1])+".hit")<<after;
 assert(call(HTTP_POST,"/api/combat/action",hit,keys[0]).status==409);
 auto end=action("end-turn",after);assert(call(HTTP_POST,"/api/combat/action",end,keys[0]).status==200);
 testClock()+=700;auto enemy=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(enemy.find("\"intent\":{\"sequence\":")!=std::string::npos);
 if(argc>1)std::ofstream(std::string(argv[1])+".enemy")<<enemy;
 const std::string path="/rpg/images/faultline-01.webp";
 std::ifstream input("phone-ui/assets/faultline-01.webp",std::ios::binary);
 const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());assert(bytes.size()>100);
 auto file=SD.open(path.c_str(),FILE_WRITE);file.write(reinterpret_cast<const uint8_t*>(bytes.data()),bytes.size());file.close();
 const auto image=call(HTTP_GET,"/assets/faultline-01.webp");assert(image.status==200&&image.type=="image/webp"&&image.body==bytes);
 // Advance the announced Raider attack, then let Weapon Strike expire without a phone hit request.
 testClock()+=1800;call(HTTP_GET,"/api/state",{},keys[0]);testClock()+=650;
 auto next=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(number(next.substr(next.find("\"combat\":")),"active")==1);
 auto unattended=action("skill-preview",next);unattended["skill"]="1";
 assert(call(HTTP_POST,"/api/combat/action",unattended,keys[0]).status==200);
 const auto running=call(HTTP_GET,"/api/state",{},keys[0]).body;
 testClock()=number(running.substr(running.find("\"skills\":")),"starts")+7200+749;
 const auto waiting=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(waiting.find("\"phase\":\"timing\"")!=std::string::npos&&waiting.find("\"hp\":23")!=std::string::npos);
 ++testClock();const auto timeout=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(timeout.find("\"hp\":15")!=std::string::npos&&timeout.find("\"amount\":8")!=std::string::npos&&timeout.find("\"timingFault\":3")!=std::string::npos);
 if(argc>1){std::ofstream(std::string(argv[1])+".timeout-before")<<waiting;std::ofstream(std::string(argv[1])+".timeout")<<timeout;}
 std::cout<<"Brakk HTTP: exact two-piece start, ownership, no extra pieces, single-tap timing, real damage, duplicate rejection, enemy intent and SD-only icon route passed\n";
}
