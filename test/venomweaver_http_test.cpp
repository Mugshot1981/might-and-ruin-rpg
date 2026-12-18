#define main retainedDungeonAcceptanceMain
#include "dungeon_acceptance_test.cpp"
#undef main
#include <sstream>
namespace {
std::string hive(){return object(combat(),"hive");}
std::string arrayValue(const std::string& value,const char* key){const auto at=value.find(std::string("\"")+key+"\":[");assert(at!=std::string::npos);const auto first=value.find('[',at);int depth=0;for(size_t n=first;n<value.size();++n){if(value[n]=='[')++depth;else if(value[n]==']'&&!--depth)return value.substr(first,n-first+1);}assert(false);return "";}
std::vector<int> list(const std::string& text){std::vector<int> out;std::stringstream stream(text);char c;int n;while(stream>>c){if(c=='['||c==','||c==' '){if(stream>>n)out.push_back(n);else stream.clear();}}return out;}
void startVenom(uint8_t count){auto q=Args{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"},{"count",std::to_string(count)}};for(int n=0;n<count;++n){q["monster"+std::to_string(n+1)]="8";q["active"+std::to_string(n+1)]="1";}const auto r=call(HTTP_POST,"/api/sandbox/start",q,keys[0]);assert(r.status==200);for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();put(18,1,1);refresh();put(19,12,4);refresh();if(count>1){put(25,4,0);refresh();}auto request=action("resume");assert(call(HTTP_POST,"/api/sandbox/action",request,keys[0]).status==200);refresh();}
void enemyStep(){testClock()+=700;refresh();}
void untilHero(){for(int n=0;n<12&&number(combat(),"active")!=1;++n)enemyStep();assert(number(combat(),"active")==1);}
}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 startVenom(1);save(".playing");assert(number(unit(2),"maxHp")==32&&number(unit(2),"ward")==15);act("end-turn");untilHero();save(".warning");for(int tile:list(arrayValue(arrayValue(hive(),"warnings"),"tiles"))){bool warning=false;for(const auto& pixel:rpg::lastOverlay.tiles[tile-1].leds){warning=warning||(pixel.red>=60&&pixel.green>=60&&pixel.blue<15);}assert(warning&&"Every announced poison hex needs its warning above ambient/unit lights.");}assert(hive().find("\"kind\":\"toxic-pool\"")!=std::string::npos&&number(unit(1),"hp")==80);
 const auto round=number(combat(),"round");testClock()+=60000;refresh();assert(number(combat(),"round")==round&&number(unit(1),"hp")==80);
 act("end-turn");untilHero();save(".pool");assert(number(unit(1),"hp")==76);const auto hazards=arrayValue(hive(),"hazards");assert(hazards!="[]");const auto tiles=list(arrayValue(hazards,"tiles"));assert(tiles.size()==3);for(int tile:tiles)assert(tile>=1&&tile<=37);
 testClock()+=60000;refresh();assert(number(unit(1),"hp")==76);
 const auto map=rpg::trialGeometry();int outside=-1;for(int d=0;d<6;++d){const int t=rpg::skillStep(map,18,d);if(t>=0&&t!=19&&std::find(tiles.begin(),tiles.end(),t+1)==tiles.end()){outside=t;break;}}assert(outside>=0);put(outside,1,1);refresh();assert(number(unit(1),"hp")==76);put(18,1,1);refresh();assert(number(unit(1),"hp")==76);
 untilHero();save(".spit");assert(number(unit(1),"hp")==60);assert(hive().find("\"hazards\":[{")!=std::string::npos);
 startVenom(2);act("end-turn");untilHero();act("end-turn");untilHero();save(".overlap");assert(number(unit(1),"hp")==76);
 std::cout<<"Venomweaver HTTP: real shared monster, telegraphed three-hex pool, ordinary ranged damage, no thinking timer, once-per-activation poison and no overlapping pool stack passed\n";
}
