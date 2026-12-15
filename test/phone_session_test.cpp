#include "support/web/phone_fixture.h"
int main(int argc,char** argv) {
  for(auto& tile:tiles)tile.fresh=tile.calibrationReady=tile.observed=true;
  assert(rpg::startPhoneService());
  const auto initial=call(HTTP_GET,"/api/state");
  if(initial.body.find("\"session\"")==std::string::npos) {
    std::cerr << "The board API must publish the temporary session\n";return 1;
  }
  const std::string boot=field(initial.body,"boot");
  assert(call(HTTP_GET,"/").status==200);
  assert(call(HTTP_GET,"/session.js").status==200);
  assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[0],false).status==403);
  assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},"invalid").status==400);
  for(int i=0;i<4;++i)
    assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[i]).status==200);
  assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[4]).status==409);
  assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[0]).body.find("\"controller\":1")!=std::string::npos);
  auto action=[&](const char* key,Args extra) {
    extra["boot"]=boot;if(!extra.count("generation"))extra["generation"]="1";
    return call(HTTP_POST,"/api/session/action",extra,key);
  };
  assert(action(keys[0],{{"action","create"},{"generation","0"},{"count","3"}}).status==200);
  assert(action(keys[1],{{"action","create"},{"count","2"}}).status==403);
  assert(action(keys[0],{{"action","claim"},{"hero","1"}}).status==200);
  assert(action(keys[1],{{"action","claim"},{"hero","1"}}).status==409);
  assert(action(keys[1],{{"action","claim"},{"hero","2"}}).status==200);
  assert(action(keys[1],{{"action","bind-start"},{"hero","1"},{"controller","1"}}).status==403);
  assert(action(keys[0],{{"action","claim"},{"hero","-1"}}).status==400);
  assert(action(keys[0],{{"action","claim"},{"hero","1"},{"generation","1x"}}).status==400);
  assert(action(keys[0],{{"action","claim"},{"hero","1"},{"generation","42949672960"}}).status==400);
  assert(action(keys[4],{{"action","claim"},{"hero","3"}}).status==403);
  assert(action(keys[0],{{"action","bind-start"},{"hero","1"}}).status==200);
  assert(action(keys[1],{{"action","bind-start"},{"hero","2"}}).status==409);
  tiles[0].match.kind=rpg::MatchKind::Known;tiles[0].match.patternId=1;tiles[0].match.facing=0;
  Args bind={{"action","bind-confirm"},{"hero","1"},{"tile","1"},{"pattern","1"}};
  assert(action(keys[0],bind).status==200);
  auto state=call(HTTP_GET,"/api/state",{},keys[0]);
  assert(state.body.find("\"me\":1")!=std::string::npos);
  assert(state.body.find("\"patternId\":1,\"tile\":1,\"facing\":0")!=std::string::npos);
  for(const char* key:keys)assert(state.body.find(key)==std::string::npos);
  if(argc>1) {
    std::ofstream snapshot(argv[1]);snapshot<<state.body;
    assert(snapshot.good());
  }
  state=call(HTTP_GET,"/api/state",{},keys[1]);
  assert(state.body.find("\"me\":2")!=std::string::npos);
  assert(call(HTTP_GET,"/api/state").body.find("\"me\":0")!=std::string::npos);
  assert(action(keys[0],{{"action","create"},{"count","2"}}).status==200);
  assert(action(keys[0],{{"action","claim"},{"hero","1"}}).status==409); // old session
  assert(call(HTTP_POST,"/api/led-test",{{"tile","1"}}).status==200 && ledCalls==1);
  assert(call(HTTP_POST,"/api/audio-test").status==202 && audioCalls==1);
  assert(rpg::startPhoneService()); // simulated ESP restart
  const std::string newBoot=field(call(HTTP_GET,"/api/state").body,"boot");
  assert(newBoot!=boot);
  assert(call(HTTP_GET,"/api/state",{},keys[0]).body.find("\"me\":0")!=std::string::npos);
  assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[0]).status==409);
  assert(call(HTTP_POST,"/api/session/join",{{"boot",newBoot},{"position","next"}},keys[0]).status==200);
  assert(action(keys[0],{{"action","create"},{"generation","0"},{"count","2"}}).status==409);
  std::cout << "Phone API: four clients, authorization, pairing, stale requests and existing tests passed\n";
}
