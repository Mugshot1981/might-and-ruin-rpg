#include "brakk_flow_fixture.h"
int main(int argc,char** argv){
 output=argc>1?argv[1]:"";assert(rpg::startPhoneService());refresh();boot=field(state,"boot");
 {const uint8_t bytes[]={1,2,3};auto portrait=SD.open("/rpg/images/test-sentry.webp",FILE_WRITE);portrait.write(bytes,sizeof(bytes));portrait.close();
  assert(call(HTTP_GET,"/rpg/images/test-sentry.webp",{},keys[0]).status==200);}
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 put(0,1,0);put(18,10,3);refresh();
 assert(call(HTTP_POST,"/api/brakk/start",{{"boot",boot},{"generation","0"},{"progression","1"}},keys[0]).status==200);refresh();
 assert(field(sequence(),"stage")=="fighting");
 for(int n=0;n<40&&combat().find("\"pending\":{")==std::string::npos;++n){
  if(number(combat(),"active")==1){assert(call(HTTP_POST,"/api/combat/action",action("end-turn"),keys[0]).status==200);refresh();}
  else{testClock()+=700;refresh();}
 }
 assert(combat().find("\"pending\":{")!=std::string::npos);
 const auto motion=object(combat(),"pending"),cue=object(combat(),"enemyMotion");
 assert(number(cue,"actor")==2&&number(cue,"from")==number(enemy(),"tile")&&number(cue,"tile")==number(motion,"tile"));
 assert(cue.find("\"lifted\":false")!=std::string::npos&&combat().find("\"portrait\":\"solar-arcanist-01.webp\"")!=std::string::npos);save(".moving");
 const auto ap=number(combat(),"ap");const int from=number(cue,"from")-1,originalFace=number(enemy(),"facing"),to=number(cue,"tile")-1,face=number(cue,"facing");
 put(-1,10,0);refresh();assert(object(combat(),"enemyMotion").find("\"lifted\":true")!=std::string::npos&&number(combat(),"ap")==ap);save(".lifted");
 put(to,10,(face+1)%6);refresh();assert(field(combat(),"block")=="restore"&&combat().find("\"enemyMotion\":null")!=std::string::npos&&number(combat(),"ap")==ap);save(".warning");
 put(from,10,originalFace);refresh();assert(combat().find("\"enemyMotion\":{")!=std::string::npos);
 put(to,10,face);tiles[to].fresh=false;refresh();assert(number(combat(),"ap")==ap&&combat().find("\"enemyMotion\":null")!=std::string::npos);
 tiles[to].fresh=true;refresh();assert(number(enemy(),"tile")==uint32_t(to+1)&&number(enemy(),"facing")==uint32_t(face));save(".after");
 std::cout<<"Enemy motion HTTP: real pending actor/source/target/portrait, confirmed lift, no view costs, wrong-facing and stale-sensor refusal, correct placement passed\n";
}
