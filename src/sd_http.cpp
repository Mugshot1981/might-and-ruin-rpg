#include "sd_http.h"
#include <esp_random.h>
#include <cstring>
#include <cctype>
namespace rpg {
namespace {
int value64(char c){if(c>='A'&&c<='Z')return c-'A';if(c>='a'&&c<='z')return c-'a'+26;if(c>='0'&&c<='9')return c-'0'+52;if(c=='+')return 62;if(c=='/')return 63;return -1;}
int hex(char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;return -1;}
bool decodePath(const char* raw,std::string& path){
  path.clear();if(!raw||std::strlen(raw)>576)return false;
  for(size_t i=0;raw[i];++i){
    if(raw[i]=='%'){if(!raw[i+1]||!raw[i+2])return false;const int a=hex(raw[i+1]),b=hex(raw[i+2]);if(a<0||b<0||!(a*16+b))return false;path+=char(a*16+b);i+=2;}
    else path+=raw[i];
  }
  return true;
}
const char* mime(const std::string& path){
  const size_t dot=path.find_last_of('.');std::string ext=dot==std::string::npos?"":path.substr(dot);
  for(char& c:ext)c=char(std::tolower(static_cast<unsigned char>(c)));
  if(ext==".png")return "image/png";
  if(ext==".webp")return "image/webp";
  if(ext==".jpg"||ext==".jpeg")return "image/jpeg";
  if(ext==".gif")return "image/gif";
  if(ext==".wav")return "audio/wav";
  if(ext==".mp3")return "audio/mpeg";
  if(ext==".ogg")return "audio/ogg";
  if(ext==".json")return "application/json";
  if(ext==".txt")return "text/plain; charset=utf-8";
  return "application/octet-stream";
}
bool entryJson(void* context,const SdEntry& entry){
  auto& json=*static_cast<String*>(context);if(json[json.length()-1]!='[')json+=',';
  json+="{\"name\":";phoneQuoted(json,entry.name.c_str());json+=",\"directory\":";json+=entry.directory?"true":"false";
  json+=",\"size\":";json+=String(entry.size);json+='}';return true;
}
}
bool sdDecodeBase64(const char* text,uint8_t* output,size_t capacity,size_t& length){
  length=0;if(!text||!output)return false;const size_t n=std::strlen(text);
  if(!n||n%4||n>((capacity+2)/3)*4)return false;
  for(size_t i=0;i<n;i+=4){
    const int a=value64(text[i]),b=value64(text[i+1]);if(a<0||b<0)return false;
    const bool pad2=text[i+2]=='=',pad3=text[i+3]=='=';
    const int c=pad2?0:value64(text[i+2]),d=pad3?0:value64(text[i+3]);
    if(c<0||d<0||(pad2&&!pad3)||((pad2||pad3)&&i+4!=n)||(pad2&&(b&15))||(!pad2&&pad3&&(c&3)))return false;
    const size_t count=pad2?1:pad3?2:3;if(length+count>capacity)return false;
    output[length++]=uint8_t((a<<2)|(b>>4));
    if(count>1)output[length++]=uint8_t((b<<4)|(c>>2));
    if(count>2)output[length++]=uint8_t((c<<6)|d);
  }
  return true;
}
bool SdHttp::allowed(){
  if(!phoneCurrentRequest(server_,boot_))return false;
  const uint8_t me=game_.controllerFor(server_.header("X-RPG-Client").c_str());
  if(!me||me!=(game_.host()?game_.host():1)){
    phoneReply(server_,403,"{\"ok\":false,\"error\":\"Only the host can manage SD files. Before a game, use the first connected phone.\"}");return false;
  }
  if(trial_.locked()||trial_.binding()||game_.bindingHero()){
    phoneReply(server_,409,"{\"ok\":false,\"error\":\"Stop combat and finish piece linking before managing SD files.\"}");return false;
  }
  return true;
}
void SdHttp::reply(SdError error){
  if(error==SdError::Ok){phoneReply(server_,200,"{\"ok\":true}");return;}
  int status=409;const char* text="SD operation failed.";
  switch(error){
    case SdError::Unavailable:status=503;text="SD is unavailable. Check the card and restart the board.";break;
    case SdError::Invalid:status=400;text="Invalid folder, filename or upload token.";break;
    case SdError::NotFound:status=404;text="Folder not found.";break;
    case SdError::Exists:text="A folder or file with this name already exists.";break;
    case SdError::Busy:text="Another upload is active. Wait for it to finish or time out.";break;
    case SdError::Io:status=507;text="The SD write failed. The previous file has been preserved.";break;
    case SdError::NoSpace:status=507;text="Not enough free SD space for a complete new copy.";break;
    case SdError::Offset:text="Upload position does not match. Retry the file.";break;
    case SdError::Integrity:status=422;text="File size or checksum does not match. The previous file has been preserved.";break;
    case SdError::Recovery:status=503;text="SD recovery could not finish. Stop using the card and check it before retrying.";break;
    case SdError::Ok:break;
  }
  String json="{\"ok\":false,\"error\":";phoneQuoted(json,text);json+='}';phoneReply(server_,status,json.c_str());
}
void SdHttp::registerRoutes(){
  server_.on("/api/sd/list",HTTP_GET,[this]{list();});
  server_.on("/api/sd/mkdir",HTTP_POST,[this]{makeDirectory();});
  server_.on("/api/sd/upload",HTTP_POST,[this]{upload();});
}
void SdHttp::appendState(String& json) const {
  const uint8_t me=game_.controllerFor(server_.header("X-RPG-Client").c_str());
  const bool permitted=me&&me==(game_.host()?game_.host():1)&&!trial_.locked()&&!trial_.binding()&&!game_.bindingHero();
  json+=",\"sd\":{\"ready\":";json+=sdService().ready()?"true":"false";
  json+=",\"busy\":";json+=sdService().busy()?"true":"false";
  json+=",\"allowed\":";json+=permitted?"true":"false";json+='}';
}
void SdHttp::list(){
  if(!allowed())return;
  uint32_t skip=0;if(!phoneUnsignedArg(server_,"skip",0,UINT32_MAX-50,skip)){reply(SdError::Invalid);return;}
  String json="{\"ok\":true,\"entries\":[";SdListing listing;
  const auto error=sdService().list(server_.arg("path").c_str(),skip,listing,&json,entryJson);
  if(error!=SdError::Ok){reply(error);return;}
  json+="],\"next\":";json+=String(listing.next);json+=",\"more\":";json+=listing.more?"true":"false";
  json+=",\"capacity\":";json+=String(listing.capacity);json+=",\"used\":";json+=String(listing.used);json+='}';
  phoneReply(server_,200,json.c_str());
}
void SdHttp::makeDirectory(){if(allowed())reply(sdService().mkdir(server_.arg("path").c_str(),server_.arg("name").c_str()));}
void SdHttp::upload(){
  if(!allowed())return;
  const uint8_t owner=game_.controllerFor(server_.header("X-RPG-Client").c_str());
  const String action=server_.arg("action");uint32_t token=0,value=0;
  if(action=="begin"){
    if(!phoneUnsignedArg(server_,"size",0,0x7fffffffu,value)){reply(SdError::Invalid);return;}
    do{esp_fill_random(&token,sizeof(token));}while(!token);
    const auto error=sdService().beginUpload(server_.arg("path").c_str(),server_.arg("name").c_str(),value,owner,token,millis());
    if(error!=SdError::Ok){reply(error);return;}
    String json="{\"ok\":true,\"token\":";json+=String(token);json+="}";phoneReply(server_,200,json.c_str());return;
  }
  if(!phoneUnsignedArg(server_,"token",1,UINT32_MAX,token)){reply(SdError::Invalid);return;}
  if(action=="chunk"){
    size_t count=0;
    if(!phoneUnsignedArg(server_,"offset",0,0x7fffffffu,value)||!sdDecodeBase64(server_.arg("data").c_str(),bytes_,sizeof(bytes_),count)){reply(SdError::Invalid);return;}
    reply(sdService().writeChunk(owner,token,value,bytes_,count,millis()));
  }else if(action=="finish"){
    if(!phoneUnsignedArg(server_,"crc",0,UINT32_MAX,value)){reply(SdError::Invalid);return;}
    reply(sdService().finishUpload(owner,token,value));
  }else if(action=="cancel")reply(sdService().cancelUpload(owner,token));
  else reply(SdError::Invalid);
}
bool SdHttp::serveFile(const char* alias){
  if(server_.method()!=HTTP_GET)return false;
  std::string decoded;
  if(alias)decoded=alias;
  else if(!decodePath(server_.uri().c_str(),decoded)||decoded.compare(0,5,"/rpg/")!=0)return false;
  File file=sdService().openRead(decoded.c_str());
  if(!file){phoneReply(server_,sdService().ready()?404:503,"{\"ok\":false,\"error\":\"SD file unavailable.\"}");return true;}
  const char* type=mime(decoded);
  server_.sendHeader("Cache-Control","no-store");server_.sendHeader("X-Content-Type-Options","nosniff");
  server_.sendHeader("Content-Security-Policy","default-src 'none'; sandbox");
  if(std::strcmp(type,"application/octet-stream")==0)server_.sendHeader("Content-Disposition","attachment");
  server_.streamFile(file,type);file.close();return true;
}
}
