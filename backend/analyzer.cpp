#include "analyzer.h"
#include <regex>
#include <sstream>
#include <vector>
struct Finding { int line; std::string severity,title,pattern,explanation,fix; };
static std::string esc(const std::string& s){std::string o;for(unsigned char c:s){if(c=='"')o+="\\\"";else if(c=='\\')o+="\\\\";else if(c=='\n')o+="\\n";else if(c=='\r')o+="\\r";else if(c=='\t')o+="\\t";else o+=char(c);}return o;}
std::string scanSourceToJson(const std::string& source){
 std::vector<Finding> f;
 const std::regex gets(R"(\bgets\s*\()",std::regex::icase), strcpy(R"(\bstrcpy\s*\()",std::regex::icase), strcat(R"(\bstrcat\s*\()",std::regex::icase), sprintf(R"(\b(sprintf|vsprintf)\s*\()",std::regex::icase), scanf(R"(\bscanf\s*\([^;]*%s)",std::regex::icase), memcpy(R"(\bmemcpy\s*\()",std::regex::icase);
 std::istringstream in(source);std::string line;int n=0;
 while(std::getline(in,line)){++n;auto p=line.find_first_not_of(" \t");if(p==std::string::npos||line.substr(p,2)=="//")continue;
  auto add=[&](const std::regex&r,const char*sev,const char*t,const char*pat,const char*why,const char*fix){if(std::regex_search(line,r))f.push_back({n,sev,t,pat,why,fix});};
  add(gets,"Critical","Unbounded input with gets()","gets()","gets() does not know the destination buffer size and may write past its boundary.","Remove gets(); prefer std::getline() with std::string.");
  add(strcpy,"High","Unbounded copy with strcpy()","strcpy()","strcpy() does not check destination capacity.","Prefer std::string or validate the destination capacity before copying.");
  add(strcat,"High","Unbounded concatenation with strcat()","strcat()","strcat() does not know how much space remains in the destination.","Prefer std::string concatenation or a capacity-checked operation.");
  add(sprintf,"High","Unbounded formatting with sprintf()/vsprintf()","sprintf()/vsprintf()","Formatted output may exceed the destination buffer.","Prefer std::snprintf() with the actual buffer capacity or use std::string.");
  add(scanf,"High","Unbounded %s input in scanf()","scanf(\"%s\")","A %s conversion without a field width can exceed the destination array.","Use a field width smaller than the array size, or read into std::string.");
  add(memcpy,"Review","Manual memory copy with memcpy()","memcpy()","An incorrect byte count can overflow the destination; inspect both lengths.","Verify destination capacity and source length before copying.");
 }
 int c=0,h=0,r=0;for(auto&x:f){if(x.severity=="Critical")++c;else if(x.severity=="High")++h;else ++r;}
 std::ostringstream o;o<<"{\"scanner\":\"BufferOverflowLab Static Scanner\",\"notice\":\"Heuristic results only; manually review all findings.\",\"summary\":{\"total\":"<<f.size()<<",\"critical\":"<<c<<",\"high\":"<<h<<",\"review\":"<<r<<"},\"findings\":[";
 for(size_t i=0;i<f.size();++i){auto&x=f[i];if(i)o<<',';o<<"{\"line\":"<<x.line<<",\"severity\":\""<<esc(x.severity)<<"\",\"title\":\""<<esc(x.title)<<"\",\"pattern\":\""<<esc(x.pattern)<<"\",\"explanation\":\""<<esc(x.explanation)<<"\",\"recommendation\":\""<<esc(x.fix)<<"\"}";}
 o<<"]}";return o.str();
}
