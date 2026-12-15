#pragma once
#include "Arduino.h"
#include <algorithm>
#include <cctype>
#include <functional>
#include <map>
#include <utility>
#include <vector>

enum HTTPMethod {HTTP_GET,HTTP_POST};
class WebServer {
 public:
  struct Response {int status=0;std::string type,body;std::map<std::string,std::string> headers;};
  explicit WebServer(int) {instance()=this;}
  static WebServer*& instance() {static WebServer* value=nullptr;return value;}
  void on(const char* path,HTTPMethod method,std::function<void()> handler) {routes_[{method,path}]=handler;}
  void onNotFound(std::function<void()> handler) {missing_=handler;}
  void collectHeaders(const char* names[],size_t count) {
    collected_.clear();for(size_t i=0;i<count;++i) collected_.push_back(lower(names[i]));
  }
  String arg(const char* name) const {
    const auto found=args_.find(name);return found==args_.end()?String():String(found->second);
  }
  String header(const char* name) const {
    const auto key=lower(name);
    if(std::find(collected_.begin(),collected_.end(),key)==collected_.end()) return String();
    const auto found=headers_.find(key);return found==headers_.end()?String():String(found->second);
  }
  void sendHeader(const char* name,const char* value) {response_.headers[name]=value;}
  void send(int status,const char* type,const String& body) {response_.status=status;response_.type=type;response_.body=body.c_str();}
  void send_P(int status,const char* type,const char* body) {send(status,type,String(body));}
  void send_P(int status,const char* type,const char* body,size_t length) {
    response_.status=status;response_.type=type;response_.body.assign(body,length);
  }
  String uri() const{return String(path_);}
  HTTPMethod method() const{return method_;}
  template<class T> size_t streamFile(T& file,const char* type){
    response_.status=200;response_.type=type;response_.body.clear();uint8_t data[256];size_t n=0;
    while((n=file.read(data,sizeof(data))))response_.body.append(reinterpret_cast<const char*>(data),n);
    return response_.body.size();
  }
  void begin() {}
  void queue(HTTPMethod method,const std::string& path,
             const std::map<std::string,std::string>& args,
             const std::map<std::string,std::string>& headers) {
    method_=method;path_=path;args_=args;headers_.clear();
    for(const auto& item:headers)headers_[lower(item.first)]=item.second;
    response_=Response();queued_=true;
  }
  void handleClient() {
    if(!queued_)return;
    queued_=false;
    const auto found=routes_.find({method_,path_});
    if(found!=routes_.end())found->second();else if(missing_)missing_();
  }
  const Response& response() const {return response_;}
 private:
  static std::string lower(std::string text) {
    for(char& c:text)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
  }
  std::map<std::pair<int,std::string>,std::function<void()>> routes_;
  std::function<void()> missing_;
  std::map<std::string,std::string> args_,headers_;
  std::vector<std::string> collected_;
  HTTPMethod method_=HTTP_GET;std::string path_;bool queued_=false;Response response_;
};
