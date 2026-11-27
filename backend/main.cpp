#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "analyzer.h"
#pragma comment(lib,"Ws2_32.lib")

static std::string response(const std::string&status,const std::string&type,const std::string&body){
 std::ostringstream o;o<<"HTTP/1.1 "<<status<<"\r\nContent-Type: "<<type<<"; charset=utf-8\r\nContent-Length: "<<body.size()<<"\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Methods: GET, POST, OPTIONS\r\nAccess-Control-Allow-Headers: Content-Type\r\nConnection: close\r\n\r\n"<<body;return o.str();
}
static void sendText(SOCKET s,const std::string&x){size_t p=0;while(p<x.size()){int n=send(s,x.data()+p,(int)(x.size()-p),0);if(n<=0)break;p+=(size_t)n;}}
static bool sourceField(const std::string&b,std::string&out){
 auto p=b.find("\"source\"");if(p==std::string::npos)return false;p=b.find(':',p);if(p==std::string::npos)return false;p=b.find('"',p);if(p==std::string::npos)return false;++p;out.clear();bool e=false;
 for(;p<b.size();++p){char c=b[p];if(e){switch(c){case'n':out+='\n';break;case'r':out+='\r';break;case't':out+='\t';break;default:out+=c;}e=false;}else if(c=='\\')e=true;else if(c=='"')return true;else out+=c;}return false;
}
static std::string readText(const std::string&p){std::ifstream f(p,std::ios::binary);if(!f)return{};std::ostringstream s;s<<f.rdbuf();return s.str();}
static void handle(SOCKET s){
 std::string req;char b[8192];size_t hend=std::string::npos,cl=0;int n;
 while((n=recv(s,b,sizeof(b),0))>0){req.append(b,n);if(req.size()>2*1024*1024)break;hend=req.find("\r\n\r\n");if(hend!=std::string::npos){std::string h=req.substr(0,hend),lo=h;std::transform(lo.begin(),lo.end(),lo.begin(),[](unsigned char c){return(char)std::tolower(c);});auto q=lo.find("content-length:");if(q!=std::string::npos){q+=15;while(q<lo.size()&&lo[q]==' ')++q;try{cl=std::stoul(lo.substr(q));}catch(...){cl=0;}}if(req.size()>=hend+4+cl)break;}}
 if(hend==std::string::npos){sendText(s,response("400 Bad Request","application/json","{\"error\":\"Bad request\"}"));return;}
 std::istringstream first(req.substr(0,hend));std::string method,path,ver;first>>method>>path>>ver;
 if(method=="OPTIONS"){sendText(s,response("204 No Content","text/plain",""));return;}
 if(method=="POST"&&path=="/scan"){std::string src;if(!sourceField(req.substr(hend+4),src)){sendText(s,response("400 Bad Request","application/json","{\"error\":\"Expected JSON source field\"}"));return;}if(src.size()>1024*1024){sendText(s,response("413 Payload Too Large","application/json","{\"error\":\"Source exceeds 1 MB\"}"));return;}sendText(s,response("200 OK","application/json",scanSourceToJson(src)));return;}
 if(method=="GET"){std::string f,t;if(path=="/"||path=="/index.html"){f="frontend/index.html";t="text/html";}else if(path=="/style.css"){f="frontend/style.css";t="text/css";}else if(path=="/script.js"){f="frontend/script.js";t="application/javascript";}if(!f.empty()){auto x=readText(f);sendText(s,x.empty()?response("404 Not Found","text/plain","Frontend file missing. Run from project root."):response("200 OK",t,x));return;}}
 sendText(s,response("404 Not Found","text/plain","Not found"));
}
int main(){WSADATA w{};if(WSAStartup(MAKEWORD(2,2),&w)){std::cerr<<"Winsock startup failed\n";return 1;}SOCKET srv=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(8080);a.sin_addr.s_addr=inet_addr("127.0.0.1");
 if(srv==INVALID_SOCKET||bind(srv,(sockaddr*)&a,sizeof(a))==SOCKET_ERROR||listen(srv,SOMAXCONN)==SOCKET_ERROR){std::cerr<<"Server start failed. Check port 8080.\n";WSACleanup();return 1;}
 std::cout<<"BufferOverflowLab running: http://127.0.0.1:8080\nKeep this window open; Ctrl+C stops it.\n";
 while(true){SOCKET c=accept(srv,nullptr,nullptr);if(c==INVALID_SOCKET)continue;handle(c);shutdown(c,SD_SEND);closesocket(c);}closesocket(srv);WSACleanup();return 0;}
