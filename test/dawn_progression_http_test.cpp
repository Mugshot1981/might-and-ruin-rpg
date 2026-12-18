#define main retainedDungeonMain
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "dungeon_acceptance_test.cpp"
#pragma GCC diagnostic pop
#undef main
static void sandboxCommand(const char* type,Args extra={}){auto q=action(type);for(const auto& v:extra)q[v.first]=v.second;assert(call(HTTP_POST,"/api/sandbox/action",q,keys[0]).status==200);refresh();}
static std::string definition(int skill){const auto data=object(combat(),"skills");const auto start=data.find("\"definitions\":[");const auto at=data.find("{\"id\":"+std::to_string(skill)+",",start);assert(at!=std::string::npos);return data.substr(at,data.find('}',at)-at+1);}
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}refresh();
 Args start={{"boot",boot},{"generation",std::to_string(number(state,"generation"))},{"revision",std::to_string(number(combat(),"revision"))},{"heroes","1"},{"owner1","1"},{"count","1"},{"monster1","9"},{"active1","1"}};
 assert(call(HTTP_POST,"/api/sandbox/start",start,keys[0]).status==200);refresh();put(18,1,0);refresh();put(rpg::skillStep(rpg::trialGeometry(),18,0),12,3);refresh();
 sandboxCommand("level",{{"actor","1"},{"level","10"}});save(".unspent");
 for(const char* id:{"8","10","24"}){auto q=action("talent-learn");q["talent"]=id;assert(call(HTTP_POST,"/api/combat/action",q,keys[0]).status==409);}refresh();
 act("talent-learn",{{"talent","9"}});save(".root");assert(number(definition(13),"power")==8&&number(definition(13),"criticalPower")==12);
 const int heals[]={8,8,9,9},criticals[]={12,13,13,14};
 for(int rank=1;rank<=3;++rank){act("talent-learn",{{"talent","24"}});save((".rank"+std::to_string(rank)).c_str());assert(number(definition(13),"power")==unsigned(heals[rank])&&number(definition(13),"criticalPower")==unsigned(criticals[rank]));}
 act("talent-learn",{{"talent","8"}});save(".beam");act("talent-learn",{{"talent","10"}});save(".both");
 assert(number(object(combat(),"talents"),"spent")==6&&number(object(combat(),"talents"),"points")==4);
 assert(field(definition(12),"name")=="Solar Beam"&&number(definition(12),"power")==16&&number(definition(12),"criticalPower")==24);
 assert(number(definition(14),"power")==20&&number(definition(14),"criticalPower")==25);
 sandboxCommand("talent-remove",{{"talent","24"}});save(".refund");assert(!hasTalent(8)&&!hasTalent(10)&&hasTalent(9)&&hasTalent(24)&&hasTalent(25)&&!hasTalent(26));assert(number(object(combat(),"talents"),"spent")==3&&number(object(combat(),"talents"),"points")==7);
 sandboxCommand("reset");save(".reset");assert(number(enemy(),"hp")==50000&&number(object(combat(),"talents"),"spent")==3);
 for(const char* key:{"mending-light","spell-power","solar-beam","dazzling-light"}){const auto name=std::string("dawnweaver-")+key+"-01.webp",url="/assets/"+name,path="/rpg/images/"+name;assert(call(HTTP_GET,url.c_str()).status==404);const uint8_t bytes[]={1,0,2};auto file=SD.open(path.c_str(),FILE_WRITE);file.write(bytes,sizeof(bytes));file.close();assert(call(HTTP_GET,url.c_str()).status==200);}
 std::cout<<"Dawn progression HTTP: paid Heal/5-10-15%powers, both fork skills, effective help, unchanged Dazzle, rank refunds/50000HP reset and four real SD aliases passed\n";
}
