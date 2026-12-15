#include "brakk_flow_fixture.h"
#include "dungeon_definition.h"
#include <vector>
namespace {
std::string dungeon(){return object(combat(),"dungeon");}
std::string unitArray(){const auto c=combat();const auto first=c.find("\"units\":[")+8;int depth=0;for(size_t n=first;n<c.size();++n){if(c[n]=='[')++depth;else if(c[n]==']'&&!--depth)return c.substr(first,n-first+1);}assert(false);return "";}
std::string unit(int id){const auto body=unitArray();const auto at=body.find("{\"id\":"+std::to_string(id)+",");assert(at!=std::string::npos);return object("{\"u\":"+body.substr(at),"u");}
bool yes(const std::string& body,const char* key){return body.find(std::string("\"")+key+"\":true")!=std::string::npos;}
void act(const char* name,Args extra={}){auto request=action(name);for(const auto& x:extra)request[x.first]=x.second;const auto response=call(HTTP_POST,"/api/combat/action",request,keys[0]);if(response.status!=200){save(".failure");std::cerr<<name<<": "<<response.body<<"\n";}assert(response.status==200);refresh();}
void placeRoom(){for(int n=0;n<20&&field(dungeon(),"stage")=="place";++n){const auto p=object(dungeon(),"expected");put(number(p,"tile")-1,number(p,"pattern"),p.find("\"facing\":null")!=std::string::npos?0:number(p,"facing"));refresh();}assert(field(dungeon(),"stage")=="explore"||field(dungeon(),"stage")=="combat");}
std::vector<std::string> units(){std::vector<std::string> out;for(int id=1;id<=12;++id){const auto body=unitArray();if(body.find("{\"id\":"+std::to_string(id)+",")!=std::string::npos)out.push_back(unit(id));}return out;}
int liveEnemies(){int n=0;for(const auto& u:units())if(number(u,"id")>1&&number(u,"hp"))++n;return n;}
void settle(){for(int n=0;n<150;++n){refresh();assert(field(combat(),"phase")!="lost");bool removed=false;for(const auto& u:units())if(number(u,"id")>1&&!number(u,"hp")){const int pattern=number(u,"patternId");for(const auto& t:tiles)if(t.match.patternId==pattern){put(-1,pattern,0);removed=true;break;}}if(removed)continue;
 if(dungeon().find("\"expected\":{")!=std::string::npos){const auto p=object(dungeon(),"expected");save(".arrival");put(number(p,"tile")-1,number(p,"pattern"),number(p,"facing"));refresh();save(".arrived");continue;}
 if(combat().find("\"pending\":{")!=std::string::npos){const auto p=object(combat(),"pending");save(".move");put(number(p,"tile")-1,number(unit(number(p,"actor")),"patternId"),number(p,"facing"));refresh();continue;}
 const auto k=object(combat(),"skills");if(k.find("\"motion\":{")!=std::string::npos){const auto m=object(k,"motion");put(number(m,"tile")-1,number(unit(number(m,"actor")),"patternId"),number(m,"facing"));refresh();continue;}
 if(number(combat(),"active")==1&&field(combat(),"block")=="none"&&k.find("\"intent\":null")!=std::string::npos&&!yes(dungeon(),"busy"))return;
 testClock()+=700;
 }save(".settle-failure");assert(false);}
std::vector<int> costs(){const auto c=combat();const auto begin=c.find("\"moves\":[")+9,end=c.find(']',begin);std::vector<int> result;size_t p=begin;while(p<end){result.push_back(std::stoi(c.substr(p)));p=c.find(',',p);if(p==std::string::npos||p>end)break;++p;}assert(result.size()==37);return result;}
int pathDistance(int from,int to){const auto g=rpg::dungeonGeometry(rpg::dungeonRoom(number(dungeon(),"room")-1));int distances[37];std::fill(distances,distances+37,999);distances[from]=0;std::vector<int> queue{from};for(size_t i=0;i<queue.size();++i)for(int d=0;d<6;++d){const auto next=rpg::skillStep(g,queue[i],d);if(next>=0&&distances[next]==999){distances[next]=distances[queue[i]]+1;queue.push_back(next);}}return distances[to];}
void walkToward(int target){settle();if(yes(combat(),"attacked")){act("end-turn");settle();}const int from=number(hero(),"tile")-1;if(from==target)return;const auto available=costs();int best=-1,score=999;for(int t=0;t<37;++t)if(available[t]&&available[t]<=int(number(combat(),"ap"))){const int s=pathDistance(t,target);if(s<score){score=s;best=t;}}if(best<0){act("end-turn");settle();return;}put(best,1,number(hero(),"facing"));refresh();settle();}
void reach(int target){for(int n=0;n<50&&int(number(hero(),"tile"))-1!=target;++n)walkToward(target);assert(int(number(hero(),"tile"))-1==target);}
void strike(int target,int skill){act("skill-preview",{{"skill",std::to_string(skill)}});const auto begins=number(object(combat(),"skills"),"starts");bool green=false;for(uint32_t t=0;t<2400&&!green;t+=25){testClock()=begins+t;refresh();const auto led=rpg::lastOverlay.tiles[target].leds[0];green=led.green>=245&&led.red>=50&&led.red<=70&&led.blue>=80;}assert(green);act("skill-hit",{{"occurred",std::to_string(testClock())}});}
void fight(){for(int iteration=0;iteration<180;++iteration){settle();if(!liveEnemies()&&yes(dungeon(),"exploring"))return;
 if(number(hero(),"hp")<45&&object(combat(),"inventory").find("\"slots\":[24,")!=std::string::npos){act("item-use",{{"slot","0"},{"item","24"}});settle();}
 if(yes(combat(),"attacked")){act("end-turn");continue;}
 int target=0,distance=999;for(const auto& u:units())if(number(u,"id")>1&&number(u,"hp")){const int d=pathDistance(number(hero(),"tile")-1,number(u,"tile")-1);if(d<distance){distance=d;target=number(u,"id");}}
 if(!target){act("end-turn");continue;}
 const int from=number(hero(),"tile")-1,to=number(unit(target),"tile")-1;const auto g=rpg::dungeonGeometry(rpg::dungeonRoom(number(dungeon(),"room")-1));const int direction=rpg::skillDirection(g,from,to),range=rpg::skillDistance(g,from,to);
 if(direction>=0&&range<=3&&(rpg::skillRay(g,from,direction,3)&(uint64_t(1)<<to))){if(int(number(hero(),"facing"))!=direction){put(from,1,direction);refresh();continue;}const int skill=range==1?1:10;const auto skills=object(combat(),"skills");const auto skillUnit=object("{\"u\":"+skills.substr(skills.find("\"units\":[")+9),"u");const auto cds=skillUnit.substr(skillUnit.find("\"cooldowns\":[")+13);std::vector<int> values;size_t at=0;for(int n=0;n<11;++n){values.push_back(std::stoi(cds.substr(at)));at=cds.find(',',at)+1;}if(values[skill-1]){act("end-turn");continue;}strike(to,skill);continue;}
 walkToward(to);
 }save(".fight-failure");assert(false);}
}
int main(int argc,char** argv){
 (void)&sequence;(void)&hit;output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();assert(call(HTTP_POST,"/api/dungeon/start",{{"boot",boot},{"generation","0"},{"heroes","1"}},keys[0]).status==200);refresh();placeRoom();
 const auto& room=rpg::dungeonRoom(0);reach(room.tile(14));settle();assert(yes(dungeon(),"canInvestigate"));const auto before=object(combat(),"inventory");act("cart-investigate");assert(field(dungeon(),"stage")=="combat"&&object(combat(),"inventory")==before);save(".alarm");
 // Let this one Worker finish its first call after the complete hero reaction.
 act("end-turn");settle();assert(units().size()==3);fight();save(".cleared");assert(number(growth(),"xp")==16&&yes(dungeon(),"exploring"));
 // Walk to the cart using real accepted moves; claim the shared bow once.
 for(int n=0;n<40&&!yes(dungeon(),"canInvestigate");++n){walkToward(room.tile(14));}assert(yes(dungeon(),"canInvestigate"));act("cart-investigate");assert(yes(dungeon(),"cartClaimed"));assert(object(combat(),"inventory").find("23")!=std::string::npos);assert(call(HTTP_POST,"/api/combat/action",action("cart-investigate"),keys[0]).status==409);refresh();
 reach(room.exit);settle();assert(yes(dungeon(),"canLeave"));save(".exit");const auto hp=number(hero(),"hp"),xp=number(growth(),"xp");const auto bag=object(combat(),"inventory");act("dungeon-next");assert(field(dungeon(),"stage")=="clear");for(auto& t:tiles)t.match=rpg::PatternMatch();refresh();placeRoom();assert(number(hero(),"hp")==hp&&number(growth(),"xp")==xp&&object(combat(),"inventory")==bag);save(".second");
 // Second room is a real Worker plus Guardian fight, not a phase shortcut.
 for(int n=0;n<40&&yes(dungeon(),"exploring");++n){walkToward(rpg::dungeonRoom(1).tile(12));}assert(!yes(dungeon(),"exploring"));fight();assert(number(growth(),"xp")>=32);reach(rpg::dungeonRoom(1).exit);settle();assert(yes(dungeon(),"canLeave"));save(".finish-ready");act("dungeon-next");assert(field(dungeon(),"stage")=="complete"&&field(combat(),"phase")=="won");save(".complete");assert(call(HTTP_POST,"/api/combat/action",action("dungeon-next"),keys[0]).status==409);
 std::cout<<"Dungeon acceptance: actual physical exploration/cart alarm/reaction/once-only Guardian arrival, real timed combat in both rooms, bow once, OOC door, true HP/stock/XP carry and complete exit passed\n";return 0;
}
