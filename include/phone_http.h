#pragma once
#include <Arduino.h>
#include <WebServer.h>
namespace rpg {
// Optional drain point for incremental JSON output. Without a callback the
// existing appenders still build the same complete String for their callers.
using JsonFlush=void (*)(String&);
void phoneReply(WebServer& server,int status,const char* text);
void phoneQuoted(String& json,const char* text);
bool phoneCurrentRequest(WebServer& server,const char* boot);
bool phoneUnsignedArg(WebServer& server,const char* name,uint32_t minimum,uint32_t maximum,uint32_t& result);
}
