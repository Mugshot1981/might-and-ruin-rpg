#include "phone_fixture.h"
static uint32_t number(const std::string& body,const char* name){const auto key=std::string("\"")+name+"\":";auto p=body.find(key);assert(p!=std::string::npos);return std::stoul(body.substr(p+key.size()));}
int main(int argc,char** argv){
 assert(rpg::startPhoneService());auto initial=call(HTTP_GET,"/api/state");const auto boot=field(initial.body,"boot");
 assert(initial.body.find("\"controllers\":0")!=std::string::npos&&initial.body.find("\"quickTrial\":{\"enabled\":true")!=std::string::npos);
 Args start={{"boot",boot},{"generation","0"}};
 assert(call(HTTP_POST,"/api/trial/start",start,keys[0]).status==409);
 assert(call(HTTP_GET,"/api/state").body.find("\"controllers\":0")!=std::string::npos);
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 auto put=[](int t,int p,int f){tiles[t].match.kind=rpg::MatchKind::Known;tiles[t].match.patternId=p;tiles[t].match.facing=f;};
 put(11,1,0);put(14,3,1);put(18,10,3);
 auto setup=call(HTTP_GET,"/api/state",{},keys[0]).body;
 if(argc>1)std::ofstream(std::string(argv[1])+".setup")<<setup;
 assert(call(HTTP_POST,"/api/trial/start",start,keys[0],false).status==403);
 assert(call(HTTP_POST,"/api/trial/start",start,keys[0]).status==200);
 auto state=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(state.find("\"patternId\":10")!=std::string::npos&&state.find("\"heroCount\":2")!=std::string::npos);
 assert(call(HTTP_POST,"/api/trial/start",start,keys[1]).status!=200);
 // Physical moves are carried out by the test only after the announcement delay.
 for(int n=0;n<50;++n){
  auto combat=state.substr(state.find("\"combat\":"));if(number(combat,"active")!=3)break;
  testClock()+=700;state=call(HTTP_GET,"/api/state",{},keys[0]).body;
  const auto marker=state.find("\"motion\":{");
  if(marker!=std::string::npos){const auto m=state.substr(marker);for(auto& t:tiles)if(t.match.patternId==10)t.match=rpg::PatternMatch();put(number(m,"tile")-1,10,number(m,"facing"));}
 }
 if(argc>1)std::ofstream(argv[1])<<state;
 for(const char* name:{"sunlance-01.webp","dazzling-light-01.webp","sword-strike-01.webp","breath-01.webp","push-01.webp","flame-leap-01.webp","healing-sparks-01.webp","veyra-01.webp","solar-arcanist-01.webp"}){
  const auto path=std::string("/rpg/images/")+name;std::ifstream input(std::string("phone-ui/assets/")+name,std::ios::binary);
  const std::string bytes((std::istreambuf_iterator<char>(input)),std::istreambuf_iterator<char>());assert(bytes.size()>100);
  auto file=SD.open(path.c_str(),FILE_WRITE);file.write(reinterpret_cast<const uint8_t*>(bytes.data()),bytes.size());file.close();
  auto response=call(HTTP_GET,(std::string("/assets/")+name).c_str());assert(response.status==200&&response.type=="image/webp"&&response.body==bytes);
 }
 std::cout<<"Quick HTTP: placement/start, one phone, calibrated boss, pre-announced movement and nine real SD image routes passed\n";
}
