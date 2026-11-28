#include "report.hpp"
#include "json_writer.hpp"
namespace sa {
void Report::add(std::string l,std::string t,std::string s,std::string k,std::string e,std::string d,std::string f,std::string v){findings.push_back({"F-"+(findings.size()<9?"0":"")+std::to_string(findings.size()+1),std::move(l),std::move(t),std::move(s),std::move(k),std::move(e),std::move(d),std::move(f),std::move(v)});}
void Report::need(std::string l,std::string m,std::string i){insufficient.push_back({std::move(l),std::move(m),std::move(i)});}
void Report::ok(std::string m){passed.push_back(std::move(m));}
std::string Report::verdict()const{for(const auto&f:findings)if(f.severity=="critical"||f.severity=="high")return "Misaligned";if(!findings.empty()||!insufficient.empty())return "Conditionally Aligned";return "Aligned";}
std::string report_json(const Report&r,const std::map<std::string,EvidenceItem>&ev){
 std::string o="{\n  \"verdict\": \""+jesc(r.verdict())+"\",\n  \"findings\":[";
 for(size_t i=0;i<r.findings.size();++i){const auto&f=r.findings[i];if(i)o+=",";o+="\n    {\"id\":\""+jesc(f.id)+"\",\"layer\":\""+jesc(f.layer)+"\",\"type\":\""+jesc(f.type)+"\",\"severity\":\""+jesc(f.severity)+"\",\"key\":\""+jesc(f.key)+"\",\"evidence\":\""+jesc(f.evidence)+"\",\"detail\":\""+jesc(f.detail)+"\",\"remediation\":\""+jesc(f.remediation)+"\",\"validate\":\""+jesc(f.validate)+"\"}";}
 o+="\n  ],\n  \"insufficient_evidence\":[";for(size_t i=0;i<r.insufficient.size();++i){const auto&g=r.insufficient[i];if(i)o+=",";o+="\n    {\"layer\":\""+jesc(g.layer)+"\",\"missing\":\""+jesc(g.missing)+"\",\"inspect\":\""+jesc(g.inspect)+"\"}";}
 o+="\n  ],\n  \"passed\":[";for(size_t i=0;i<r.passed.size();++i){if(i)o+=",";o+="\""+jesc(r.passed[i])+"\"";}o+="],\n  \"evidence\":"+manifest_json(ev)+"}\n";return o;
}
std::string manifest_json(const std::map<std::string,EvidenceItem>&ev){std::string o="{\n";size_t n=0;for(const auto&x:ev){const auto&label=x.first;const auto&v=x.second;o+=" \""+jesc(label)+"\": {\"source\": \""+jesc(v.source)+"\", \"file\": \""+jesc(v.file)+"\", \"sha256\": \""+jesc(v.sha256)+"\", \"captured\": \""+jesc(v.captured)+"\"}"+(++n<ev.size()?",":"")+"\n";}o+="}\n";return o;}
}
