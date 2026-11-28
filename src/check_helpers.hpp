#pragma once
#include "checks.hpp"
#include "util.hpp"
#include <regex>
#include <map>
#include <vector>
#include <set>
#include <filesystem>
#include <sys/stat.h>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <cctype>
namespace sa::check {
using KV=std::map<std::string,std::string>;
using Jail=std::map<std::string,std::string>;
using Jails=std::map<std::string,Jail>;
inline std::string trim(std::string s){auto a=s.find_first_not_of(" \t\r\n");if(a==std::string::npos)return {};auto b=s.find_last_not_of(" \t\r\n");return s.substr(a,b-a+1);}
inline KV kv(const std::string&p){KV d;std::istringstream in(read_file(p));std::string l;while(std::getline(in,l)){l=trim(l);if(l.empty()||l[0]=='#')continue;auto n=l.find('=');if(n!=std::string::npos)d[trim(l.substr(0,n))]=trim(l.substr(n+1));}return d;}
inline bool yes(const KV&d,const std::string&k,bool def=false){auto i=d.find(k);std::string v=i==d.end()?(def?"YES":"NO"):i->second;std::transform(v.begin(),v.end(),v.begin(),[](unsigned char c){return char(std::toupper(c));});return v=="YES"||v=="TRUE"||v=="1"||v=="ON";}
inline bool has(const std::string&s,const std::string&p){return s.find(p)!=std::string::npos;}
inline bool match(const std::string&s,const std::string&r){return std::regex_search(s,std::regex(r,std::regex::icase));}
inline std::vector<std::string> all(const std::string&s,const std::string&r,int group=1){std::vector<std::string>v;std::regex re(r);for(std::sregex_iterator i(s.begin(),s.end(),re),e;i!=e;++i)if(group<(int)i->size())v.push_back((*i)[group]);return v;}
inline std::string clean_list(std::string s){for(char&c:s)if(c=='['||c==']'||c=='\''||c=='"')c=' ';return trim(s);}
inline bool logpath(const std::string&configured,const std::string&actual){std::istringstream in(clean_list(configured));std::string p;while(in>>p)if(p==actual||glob_match(p,actual)||(!std::filesystem::path(p).parent_path().empty()&&actual.find(p)!=std::string::npos))return true;return false;}
inline void add(Report&r,const std::string&layer,const std::string&type,const std::string&sev,const std::string&key,const std::string&ev,const std::string&detail,const std::string&fix,const std::string&validate){r.add(layer,type,sev,key,ev,detail,fix,validate);}
inline std::string real(const std::string&p){std::error_code e;auto x=std::filesystem::canonical(p,e);return e?std::filesystem::absolute(p).lexically_normal().string():x.string();}
inline bool readable(const std::string&p){std::ifstream f(p);return bool(f);}
inline std::vector<std::string> lines(const std::string&s){std::vector<std::string>v;std::istringstream in(s);std::string l;while(std::getline(in,l))v.push_back(l);return v;}
}
