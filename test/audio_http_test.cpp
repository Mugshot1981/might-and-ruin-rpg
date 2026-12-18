#include "phone_fixture.h"
#include "combat_profile.h"
int main(int argc,char** argv){
 assert(rpg::startPhoneService());const auto initial=call(HTTP_GET,"/api/state");const auto boot=field(initial.body,"boot");if(argc>1)std::ofstream(argv[1])<<initial.body;
 assert(initial.body.find("\"volumes\":{\"ambience\":25,\"effects\":75,\"version\":1}")!=std::string::npos);
 Args change={{"boot",boot},{"version","1"},{"ambience","0"},{"effects","100"}};
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0],false).status==403);
 auto bad=change;bad["boot"]="old";assert(call(HTTP_POST,"/api/audio/volume",bad,keys[0]).status==409);
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==200);
 const auto guest=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(guest.find("\"controllers\":0")!=std::string::npos&&guest.find("\"heroCount\":0")!=std::string::npos&&guest.find("\"phase\":\"setup\"")!=std::string::npos);
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==409);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[0]).status==200);
 change["version"]="2";change["ambience"]="15";change["effects"]="50";assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==200);
 const auto applied=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(applied.find("\"volumes\":{\"ambience\":15,\"effects\":50,\"version\":3}")!=std::string::npos);
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==409);
 for(const char* invalid:{"-1","101","1.5","x",""}){bad=change;bad["version"]="3";bad["ambience"]=invalid;assert(call(HTTP_POST,"/api/audio/volume",bad,keys[0]).status==400);}
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[1]).status==200);
 change["version"]="3";change["ambience"]="60";change["effects"]="20";assert(call(HTTP_POST,"/api/audio/volume",change,keys[1]).status==200);
 const auto shared=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(shared.find("\"volumes\":{\"ambience\":60,\"effects\":20,\"version\":4}")!=std::string::npos);
 // Once a test is playing, an unregistered browser still cannot change its volume.
 auto num=[](const std::string& body,const char* key){const auto at=body.find(std::string("\"")+key+"\":");assert(at!=std::string::npos);return std::stoul(body.substr(at+std::string(key).size()+3));};
 const auto current=call(HTTP_GET,"/api/state",{},keys[0]).body;
 Args start={{"boot",boot},{"generation",std::to_string(num(current,"generation"))},{"heroes","1"}};assert(call(HTTP_POST,"/api/dungeon/start",start,keys[0]).status==200);
 for(auto& t:tiles){t.fresh=t.observed=t.calibrationReady=true;t.match=rpg::PatternMatch();}
 std::string playing;
 for(int n=0;n<16;++n){playing=call(HTTP_GET,"/api/state",{},keys[0]).body;if(playing.find("\"phase\":\"playing\"")!=std::string::npos)break;const auto at=playing.find("\"expected\":{");if(at==std::string::npos)continue;const auto expected=playing.substr(at);auto& piece=tiles[num(expected,"tile")-1].match;piece.kind=rpg::MatchKind::Known;piece.patternId=num(expected,"pattern");piece.facing=expected.find("\"facing\":null")==std::string::npos?num(expected,"facing"):0;}
 assert(playing.find("\"phase\":\"playing\"")!=std::string::npos);change["version"]="4";assert(call(HTTP_POST,"/api/audio/volume",change,keys[2]).status==403);
 assert(playing.find("\"volumes\":{\"ambience\":60,\"effects\":20,\"version\":4}")!=std::string::npos);
 std::cout<<"Audio HTTP: pregame volume without joining, boot/marker/range/stale guards and shared joined-controller RAM settings passed\n";
}
