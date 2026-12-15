#include "phone_fixture.h"
int main(){
 assert(rpg::startPhoneService());const auto initial=call(HTTP_GET,"/api/state");const auto boot=field(initial.body,"boot");
 assert(initial.body.find("\"volumes\":{\"ambience\":25,\"effects\":75,\"version\":1}")!=std::string::npos);
 Args change={{"boot",boot},{"version","1"},{"ambience","0"},{"effects","100"}};
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==403);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[0]).status==200);
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0],false).status==403);
 auto bad=change;bad["boot"]="old";assert(call(HTTP_POST,"/api/audio/volume",bad,keys[0]).status==409);
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==200);
 const auto applied=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(applied.find("\"volumes\":{\"ambience\":0,\"effects\":100,\"version\":2}")!=std::string::npos);
 assert(call(HTTP_POST,"/api/audio/volume",change,keys[0]).status==409);
 for(const char* invalid:{"-1","101","1.5","x",""}){bad=change;bad["version"]="2";bad["ambience"]=invalid;assert(call(HTTP_POST,"/api/audio/volume",bad,keys[0]).status==400);}
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[1]).status==200);
 change["version"]="2";change["ambience"]="60";change["effects"]="20";assert(call(HTTP_POST,"/api/audio/volume",change,keys[1]).status==200);
 const auto shared=call(HTTP_GET,"/api/state",{},keys[0]).body;assert(shared.find("\"volumes\":{\"ambience\":60,\"effects\":20,\"version\":3}")!=std::string::npos);
 std::cout<<"Audio HTTP: defaults, identity/boot/marker, range validation, stale writes and shared RAM settings passed\n";
}
