#include "support/web/phone_fixture.h"
int main(){
 using namespace rpg;for(auto& t:tiles)t.fresh=t.observed=t.calibrationReady=true;
 assert(startPhoneService());const auto boot=field(call(HTTP_GET,"/api/state").body,"boot");
 for(int i=0;i<2;++i)assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[i]).status==200);
 const auto action=[&](Args body,const char* key=keys[0]){body["boot"]=boot;return call(HTTP_POST,"/api/session/action",body,key);};
 for(const Args& bad: {Args{{"characters","3,3"},{"owners","1,2"}},Args{{"characters","3,4"},{"owners","1,3"}},Args{{"characters","3,x"},{"owners","1,2"}},Args{{"characters","3,4"},{"owners","1"}}}){
  auto request=bad;request["action"]="create";request["generation"]="0";request["count"]="2";assert(action(request).status>=400);
  assert(call(HTTP_GET,"/api/state",{},keys[0]).body.find("\"heroCount\":0")!=std::string::npos);
 }
 assert(action({{"action","create"},{"generation","0"},{"count","2"},{"characters","3,1"},{"owners","2,1"}}).status==200);
 const auto state=call(HTTP_GET,"/api/state",{},keys[1]).body;
 assert(state.find("\"id\":1,\"characterId\":3,\"controller\":2")!=std::string::npos);
 assert(state.find("\"id\":2,\"characterId\":1,\"controller\":1")!=std::string::npos);
 assert(action({{"action","bind-start"},{"generation","1"},{"hero","1"}}).status==403);
 assert(action({{"action","bind-start"},{"generation","1"},{"hero","1"}},keys[1]).status==200);
 assert(action({{"action","create"},{"generation","1"},{"count","1"},{"characters","4"},{"owners","2"}},keys[1]).status==403);
 assert(call(HTTP_GET,"/app.js").status==200&&call(HTTP_GET,"/pregame.js").status==200&&call(HTTP_GET,"/camera.js").status==200);
 std::cout<<"Configured party API: strict lists, atomic invalid-input refusal, separate character/actor/phone identity and owner authorization passed\n";
}
