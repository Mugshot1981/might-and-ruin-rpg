#include "phone_http.h"
namespace rpg {
void phoneQuoted(String& json,const char* text) {
  static const char* hex="0123456789abcdef";json+='"';
  for(const unsigned char* p=reinterpret_cast<const unsigned char*>(text);p && *p;++p) {
    if(*p=='"' || *p=='\\') {json+='\\';json+=char(*p);}
    else if(*p<32) {json+="\\u00";json+=hex[*p>>4];json+=hex[*p&15];}
    else json+=char(*p);
  }
  json+='"';
}
void phoneReply(WebServer& server,int status,const char* text) {
  server.sendHeader("Cache-Control","no-store");server.send(status,"application/json; charset=utf-8",text);
}
bool phoneCurrentRequest(WebServer& server,const char* boot) {
  if(server.header("X-RPG-Request")!="1") {
    phoneReply(server,403,"{\"ok\":false,\"error\":\"Open the RPG page to perform this action.\"}");return false;
  }
  if(server.arg("boot")!=boot) {
    phoneReply(server,409,"{\"ok\":false,\"error\":\"The board restarted. Wait for the new session data.\"}");return false;
  }
  return true;
}
bool phoneUnsignedArg(WebServer& server,const char* name,uint32_t minimum,uint32_t maximum,uint32_t& result) {
  const String value=server.arg(name);if(!value.length() || value.length()>10)return false;
  uint32_t number=0;
  for(size_t i=0;i<value.length();++i) {
    const char c=value[i];if(c<'0' || c>'9')return false;
    const uint8_t digit=c-'0';
    if(number>UINT32_MAX/10 || (number==UINT32_MAX/10 && digit>UINT32_MAX%10))return false;
    number=number*10+digit;
  }
  if(number<minimum || number>maximum)return false;
  result=number;return true;
}
}
