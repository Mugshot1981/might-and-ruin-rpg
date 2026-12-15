#include "support/web/phone_fixture.h"
#include "sd_http.h"
static uint32_t number(const std::string& body,const char* name){
  const std::string key=std::string("\"")+name+"\":";const auto at=body.find(key);assert(at!=std::string::npos);return std::stoul(body.substr(at+key.size()));
}
int main(){
 using namespace rpg;
 for(auto& t:tiles)t.fresh=t.observed=t.calibrationReady=true;
 assert(startPhoneService());const auto boot=field(call(HTTP_GET,"/api/state").body,"boot");
 const auto transfer=[&](Args args,const char* key=keys[0]){args["boot"]=boot;return call(HTTP_POST,"/api/sd/upload",args,key);};
 const auto list=[&](const char* path,const char* key=keys[0]){return call(HTTP_GET,"/api/sd/list",{{"boot",boot},{"path",path},{"skip","0"}},key);};
 assert(call(HTTP_GET,"/maintenance").status==200&&call(HTTP_GET,"/maintenance.js").status==200&&call(HTTP_GET,"/client-identity.js").status==200);
 assert(list("/rpg").status==403);
 for(int i=0;i<2;++i)assert(call(HTTP_POST,"/api/session/join",{{"boot",boot},{"position","next"}},keys[i]).status==200);
 assert(list("/rpg",keys[1]).status==403);assert(list("/rpg").status==200);
 assert(call(HTTP_POST,"/api/sd/mkdir",{{"boot",boot},{"path","/rpg"},{"name","audio"}},keys[0],false).status==403);
 assert(call(HTTP_POST,"/api/sd/mkdir",{{"boot","old"},{"path","/rpg"},{"name","audio"}},keys[0]).status==409);
 assert(call(HTTP_POST,"/api/sd/mkdir",{{"boot",boot},{"path","/rpg"},{"name","audio"}},keys[0]).status==200);
 assert(list("/assets").status==400);assert(list("/rpg/../assets").status==400);
 assert(transfer({{"action","begin"},{"path","/assets"},{"name","no.bin"},{"size","6"}}).status==400);
 auto begun=transfer({{"action","begin"},{"path","/rpg/audio"},{"name","sound.bin"},{"size","6"}});assert(begun.status==200);
 const auto token=std::to_string(number(begun.body,"token"));
 assert(transfer({{"action","begin"},{"path","/rpg/audio"},{"name","second.bin"},{"size","0"}}).status==409);
 assert(call(HTTP_POST,"/api/session/action",{{"boot",boot},{"generation","0"},{"action","create"},{"count","1"}},keys[0]).status==409);
 assert(call(HTTP_POST,"/api/combat/action",{{"boot",boot},{"generation","0"},{"revision","0"},{"action","start"}},keys[0]).status==409);
 assert(transfer({{"action","chunk"},{"token",token},{"offset","0"},{"data","AAEC/wAR"}},keys[1]).status==403);
 assert(transfer({{"action","chunk"},{"token",token},{"offset","0"},{"data","AAEC/wAR"}}).status==200);
 assert(transfer({{"action","chunk"},{"token",token},{"offset","0"},{"data","AAEC/wAR"}}).status==409);
 const uint8_t bytes[]={0,1,2,255,0,17};const uint32_t crc=sdCrc32(0xffffffff,bytes,sizeof(bytes))^0xffffffff;
 assert(transfer({{"action","finish"},{"token",token},{"crc",std::to_string(crc)}}).status==200);
 const auto read=call(HTTP_GET,"/rpg/audio/sound.bin");assert(read.status==200&&read.body==std::string(reinterpret_cast<const char*>(bytes),6));
 assert(read.headers.at("Content-Disposition")=="attachment"&&read.headers.at("Cache-Control")=="no-store");
 assert(call(HTTP_GET,"/rpg/%2e%2e/assets/test.png").status==404);
 assert(call(HTTP_GET,"/rpg/.mr-part").status==404);
 assert(call(HTTP_GET,"/assets/brakk-01.webp").headers.at("Cache-Control")=="no-store");
 uint8_t decoded[6];size_t length=0;
 assert(sdDecodeBase64("AAEC/wAR",decoded,sizeof(decoded),length)&&length==6&&std::memcmp(decoded,bytes,6)==0);
 for(const char* data:{"AAA","=AAA","AB==","AAB=","AA==AA==","!AAA","AAAA====","AAAAAA=="})assert(!sdDecodeBase64(data,decoded,3,length));
 assert(sdDecodeBase64("AA==",decoded,1,length)&&length==1&&decoded[0]==0);
 assert(call(HTTP_POST,"/api/session/action",{{"boot",boot},{"generation","0"},{"action","create"},{"count","1"}},keys[1]).status==200);
 assert(list("/rpg").status==403&&list("/rpg",keys[1]).status==200); // The actual host replaces the pregame first-phone rule.
 assert(call(HTTP_POST,"/api/session/action",{{"boot",boot},{"generation","1"},{"action","claim"},{"hero","1"}},keys[1]).status==200);
 assert(call(HTTP_POST,"/api/session/action",{{"boot",boot},{"generation","1"},{"action","bind-start"},{"hero","1"}},keys[1]).status==200);
 assert(transfer({{"action","begin"},{"path","/rpg/audio"},{"name","blocked.bin"},{"size","0"}},keys[1]).status==409);
 std::cout<<"SD HTTP: host/boot/marker checks, confined paths, binary base64, checksum, duplicate rejection and combat/session exclusion passed\n";
}
