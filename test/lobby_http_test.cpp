#include "phone_fixture.h"
int main(int argc,char** argv){
 assert(rpg::startPhoneService());auto raw=call(HTTP_GET,"/api/state");auto boot=field(raw.body,"boot");
 assert(raw.body.find("\"controllers\":0")!=std::string::npos);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot}},keys[4]).status==400);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","1"},{"generation","0"}},keys[0]).status==200);
 auto state=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(state.find("\"host\":1")!=std::string::npos);
 assert(state.find("\"heroCount\":0")!=std::string::npos);
 auto number=[](const std::string& s,const char* f){std::string q=std::string("\"")+f+"\":";auto p=s.find(q);assert(p!=std::string::npos);return std::stoul(s.substr(p+q.size()));};
 auto lobby=[&](const char* action,const char* key,const Args& extra=Args{}){auto current=call(HTTP_GET,"/api/state",{},key).body;Args a=extra;a["boot"]=boot;a["generation"]=std::to_string(number(current,"generation"));a["revision"]=std::to_string(number(current,"lobbyRevision"));a["action"]=action;return call(HTTP_POST,"/api/lobby/action",a,key);};
 assert(lobby("players",keys[0],{{"count","2"}}).status==200);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","2"},{"generation","0"}},keys[1]).status==200);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","2"},{"generation","0"}},keys[2]).status==409);
 assert(lobby("characters",keys[1]).status==403);assert(lobby("characters",keys[0]).status==200);
 assert(lobby("choose",keys[0],{{"character","1"}}).status==200);
 assert(lobby("choose",keys[1],{{"character","1"}}).status==409);
 assert(lobby("choose",keys[1],{{"character","2"}}).status==200);
 assert(lobby("confirm",keys[0]).status==200);assert(lobby("confirm",keys[1]).status==200);
 assert(lobby("dungeon",keys[1],{{"dungeon","first"}}).status==403);
 assert(lobby("dungeon",keys[0],{{"dungeon","other"}}).status==400);
 assert(lobby("dungeon",keys[0],{{"dungeon","first"}}).status==200);
 state=call(HTTP_GET,"/api/state",{},keys[0]).body;
 assert(state.find("\"characterId\":2,\"controller\":2,\"patternId\":3")!=std::string::npos);
 assert(state.find("\"heroCount\":2")!=std::string::npos);
 assert(call(HTTP_POST,"/api/session/action",{{"boot",boot},{"generation","1"},{"action","create"},{"count","4"}},keys[0]).status==409);
 auto revision=std::to_string(number(state,"revision"));
 for(auto& t:tiles)t.fresh=t.observed=t.calibrationReady=true;
 auto& reserved=tiles[33];reserved.match.kind=rpg::MatchKind::Known;reserved.match.patternId=2;reserved.match.facing=0;
 assert(call(HTTP_POST,"/api/combat/action",{{"boot",boot},{"generation","1"},{"revision",revision},{"action","bind-start"},{"enemy","3"}},keys[0]).status==200);
 revision=std::to_string(number(call(HTTP_GET,"/api/state",{},keys[0]).body,"revision"));
 auto refused=call(HTTP_POST,"/api/combat/action",{{"boot",boot},{"generation","1"},{"revision",revision},{"action","bind-confirm"},{"enemy","3"},{"tile","34"},{"pattern","2"}},keys[0]);
 assert(refused.status==409&&refused.body.find("pattern")!=std::string::npos);
 assert(call(HTTP_POST,"/api/session/join",{{"boot",boot}},keys[2]).status==400);
 if(argc>1)std::ofstream(argv[1])<<state;
 std::cout<<"Managed lobby HTTP: explicit slots, personal choices, host dungeon and fixed patterns passed\n";
}
