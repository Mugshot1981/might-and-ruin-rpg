#include "support/web/phone_fixture.h"

static uint32_t numeric(const std::string& body,const char* name) {
  const std::string token=std::string("\"")+name+"\":";
  const auto pos=body.find(token,body.find("\"combat\":"));assert(pos!=std::string::npos);
  return std::stoul(body.substr(pos+token.size()));
}
int main(int argc,char** argv) {
  bool found=false;
  for(int attempt=0;attempt<32 && !found;++attempt) {
    for(auto& t:tiles) {t=rpg::TileObservation();t.fresh=t.observed=t.calibrationReady=true;}
    const int positions[]={11,18,8};
    for(uint8_t p=0;p<3;++p) {auto& t=tiles[positions[p]];t.match.kind=rpg::MatchKind::Known;t.match.patternId=p+1;t.match.facing=p?3:0;}
    assert(rpg::startPhoneService());const auto initial=call(HTTP_GET,"/api/state");const auto boot=field(initial.body,"boot");
    assert(call(HTTP_GET,"/style.css").status==200 && call(HTTP_GET,"/room.js").status==200 && call(HTTP_GET,"/ui.js").status==200);
    for(const char* url:{"/assets/brakk-01.webp","/assets/stone-02.webp","/assets/cinzel-01.ttf","/assets/alegreya-regular-01.ttf","/assets/alegreya-bold-01.ttf"}) {
      const auto response=call(HTTP_GET,url);assert(response.status==200);
      if(std::string(url).find(".webp")!=std::string::npos)assert(response.type=="image/webp");
      assert(response.body.size()==3 && response.body[0]==1 && response.body[1]==0 && response.body[2]==2);
      const bool compressed=std::string(url).find(".ttf")!=std::string::npos;
      assert(compressed==(response.headers.count("Content-Encoding")!=0));
      if(compressed)assert(response.headers.at("Content-Encoding")=="gzip");
    }
    assert(call(HTTP_GET,"/assets/font-licenses.txt").status==200);
    assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[0]).status==200);
    auto action=[&](Args args){args["boot"]=boot;if(!args.count("generation"))args["generation"]="1";return call(HTTP_POST,"/api/session/action",args,keys[0]);};
    assert(action({{"action","create"},{"generation","0"},{"count","0"}}).status==400);
    assert(action({{"action","create"},{"generation","0"},{"count","1"}}).status==200);
    assert(action({{"action","claim"},{"hero","1"}}).status==200);
    assert(action({{"action","bind-start"},{"hero","1"}}).status==200);
    assert(action({{"action","bind-confirm"},{"hero","1"},{"tile","12"},{"pattern","1"}}).status==200);
    auto combat=[&](Args args){args["boot"]=boot;args["generation"]="1";args["revision"]=std::to_string(numeric(call(HTTP_GET,"/api/state",{},keys[0]).body,"revision"));return call(HTTP_POST,"/api/combat/action",args,keys[0]);};
    for(uint8_t id=2;id<=3;++id) {
      assert(combat({{"action","bind-start"},{"enemy",std::to_string(id)}}).status==200);
      assert(combat({{"action","bind-confirm"},{"enemy",std::to_string(id)},{"tile",std::to_string(positions[id-1]+1)},{"pattern",std::to_string(id)}}).status==200);
    }
    const auto setup=call(HTTP_GET,"/api/state",{},keys[0]);
    assert(setup.body.find("\"heroCount\":1")!=std::string::npos && setup.body.find("\"maxHp\":15")!=std::string::npos);
    assert(combat({{"action","start"}}).status==200);
    const auto current=call(HTTP_GET,"/api/state",{},keys[0]);
    assert(current.body.find("\"partySize\":1")!=std::string::npos);
    assert(current.body.find("\"room\":{")!=std::string::npos && current.body.find("\"floor\":[")!=std::string::npos);
    found=numeric(current.body,"active")==1;
    if(found && argc>1) {
      std::ofstream out(argv[1]);out<<current.body;assert(out.good());
      std::ofstream prepare(std::string(argv[1])+".setup");prepare<<setup.body;assert(prepare.good());
      assert(combat({{"action","attack"},{"actor","1"},{"target","2"}}).status==200);
      std::ofstream hit(std::string(argv[1])+".afterattack");hit<<call(HTTP_GET,"/api/state",{},keys[0]).body;assert(hit.good());
    }
  }
  assert(found);
  std::cout<<"Solo board API checks: one hero, scaled mobs, room state and binary offline assets passed\n";
}
