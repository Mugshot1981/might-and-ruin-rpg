#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
namespace {
void command(const char* type,Args extra={}){auto q=action(type);for(const auto& v:extra)q[v.first]=v.second;const auto r=call(HTTP_POST,"/api/sandbox/action",q,keys[0]);if(r.status!=200)std::cerr<<type<<": "<<r.body<<"\n";assert(r.status==200);refresh();}
void removeFoot(int pattern){for(auto& t:tiles)if(t.match.patternId==pattern)t.match=rpg::PatternMatch();refresh();}
void tick(int dt=700){testClock()+=dt;refresh();}
void untilHero(){for(int n=0;n<40&&number(combat(),"active")!=1;++n){const auto p=combat().find("\"pending\":{")!=std::string::npos?object(combat(),"pending"):"";if(p!="null"&&p!=""){const int actor=number(p,"actor");put(number(p,"tile")-1,number(unit(actor),"patternId"),number(p,"facing"));}tick();}assert(number(combat(),"active")==1);}
std::string hive(){return object(combat(),"hive");}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 assert(call(HTTP_POST,"/api/sandbox/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"},{"count","1"},{"monster1","7"},{"active1","1"}},keys[0]).status==200);refresh();put(18,1,1);refresh();put(19,12,4);refresh();command("resume");const auto audioBefore=skillAudioCalls;act("end-turn");untilHero();assert(number(unit(1),"hp")==62);assert(skillAudioCalls-audioBefore==1&&"One insect-plus-hit chain per ordinary Burrower attack.");
 act("end-turn");tick();save(".lift");assert(field(object(hive(),"motion"),"kind")=="lift");removeFoot(12);save(".underground");assert(yes(unit(2),"submerged")&&number(combat(),"active")==1);
 auto preview=action("skill-preview");preview["actor"]="1";preview["skill"]="1";assert(call(HTTP_POST,"/api/combat/action",preview,keys[0]).status!=200);
 act("end-turn");untilHero();save(".warning");tick(1100);command("pause");save(".paused");auto bad=action("dummy");bad["actor"]="2";bad["active"]="0";assert(call(HTTP_POST,"/api/sandbox/action",bad,keys[0]).status!=200);command("resume");act("end-turn");tick();save(".place");const auto m=object(hive(),"motion");assert(field(m,"kind")=="place");
 const int tile=number(m,"tile")-1,face=number(m,"facing");bool white=false,glow=false;for(const auto& led:rpg::lastOverlay.tiles[tile].leds){white|=led.red>=230&&led.green>=230&&led.blue>=230;glow|=led.blue>=150&&led.green>=100;}assert(white&&glow);
 put(tile,12,(face+1)%6);refresh();assert(yes(unit(2),"submerged")&&number(unit(1),"hp")==62);put(tile,12,face);refresh();untilHero();save(".emerged");assert(!yes(unit(2),"submerged")&&number(unit(1),"hp")==38);
 tick(1100);command("pause");command("reset");save(".reset");assert(!yes(unit(2),"submerged")&&number(unit(2),"hp")==40&&number(unit(1),"hp")==80);
 std::cout<<"Burrower HTTP: actual player foot12, ordinary attack, lift/untargetable/warning/place overlay data, cyan+white LEDs, facing guard, damage26, underground pause/resume and complete reset passed\n";
 return 0;
}
