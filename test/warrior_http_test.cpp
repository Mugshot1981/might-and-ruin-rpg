#include "brakk_flow_fixture.h"
namespace {
void command(const char* type,Args extra={}){auto q=action(type);for(const auto& v:extra)q[v.first]=v.second;const auto r=call(HTTP_POST,"/api/sandbox/action",q,keys[0]);if(r.status!=200)std::cerr<<type<<": "<<r.body<<"\n";assert(r.status==200);refresh();}
void learn(uint8_t id){auto q=action("talent-learn");q["talent"]=std::to_string(id);const auto r=call(HTTP_POST,"/api/combat/action",q,keys[0]);if(r.status!=200)std::cerr<<r.body<<"\n";assert(r.status==200);refresh();}
}
int main(int argc,char** argv){
 (void)&hit;(void)&sequence;output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 assert(call(HTTP_POST,"/api/sandbox/start",{{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","2"},{"count","1"},{"monster1","5"},{"active1","0"}},keys[0]).status==200);refresh();put(18,1,1);put(11,3,0);refresh();put(19,12,4);refresh();save(".initial");
 command("level",{{"level","20"}});save(".ready");
 auto q=action("talent-learn");q["talent"]="7";assert(call(HTTP_POST,"/api/combat/action",q,keys[0]).status==409);refresh();
 learn(1);save(".breach");
 for(uint8_t rank=1;rank<=3;++rank){q=action("talent-learn");q["talent"]="17";assert(call(HTTP_POST,"/api/combat/action",q,keys[1]).status!=200);assert(call(HTTP_POST,"/api/combat/action",q,keys[0],false).status==403);assert(call(HTTP_POST,"/api/combat/action",q,keys[0]).status==200);assert(call(HTTP_POST,"/api/combat/action",q,keys[0]).status==409);refresh();save(rank==1?".armor1":rank==2?".armor2":".armor3");if(rank<3){q=action("talent-learn");q["talent"]="7";assert(call(HTTP_POST,"/api/combat/action",q,keys[0]).status==409);refresh();}}
 const auto hp=number(hero(),"hp");for(int rank=0;rank<4;++rank)learn(20);learn(7);save(".full");assert(number(hero(),"hp")==hp&&number(hero(),"maxHp")==187);assert(number(object(combat(),"equipment"),"baseArmor")==10&&number(object(combat(),"equipment"),"armor")==12);assert(number(object(combat(),"talents"),"spent")==9);
 command("level",{{"actor","2"},{"level","3"}});q=action("talent-learn");q["actor"]="2";q["talent"]="9";assert(call(HTTP_POST,"/api/combat/action",q,keys[0]).status==200);refresh();state=call(HTTP_GET,"/api/state",{{"hero","2"}},keys[0]).body;save(".other");refresh();
 command("talent-remove",{{"talent","17"}});save(".removed");assert(number(object(combat(),"talents"),"spent")==3&&number(hero(),"maxHp")==156&&number(hero(),"hp")==hp);
 // New image aliases stream the exact SD file; missing new art remains a real404.
 for(const char* name:{"warrior-breach-01.webp","warrior-faultline-01.webp","warrior-armor-01.webp","warrior-health-01.webp"}){const auto path=std::string("/assets/")+name;assert(call(HTTP_GET,path.c_str()).status==404);const auto sd=std::string("/rpg/images/")+name;const uint8_t bytes[]={1,0,2};auto file=SD.open(sd.c_str(),FILE_WRITE);file.write(bytes,sizeof(bytes));file.close();assert(call(HTTP_GET,path.c_str()).status==200);}
 std::cout<<"Warrior HTTP: actual v3 states, rank purchases, owner/request/stale guards, mandatory Armor, no heal, independent hero bank, cascade refund and four SD routes passed\n";
}
