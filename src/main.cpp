#include "checks.hpp"
#include "baseline.hpp"
#include "report.hpp"
#include "util.hpp"
#include <iostream>
#include <cstdlib>
namespace { int verdict_code(const std::string&v){return v=="Aligned"?0:v=="Conditionally Aligned"?1:2;} }
int main(int argc,char**argv){
 std::string out="stackalign-evidence",web="/var/www/ljrseals-dev",ftp="/srv/ljrseals-dev-ftp",vsftpd="/etc/vsftpd.conf",baseline;bool json=false;
 for(int i=1;i<argc;++i){std::string a=argv[i];auto val=[&](){if(i+1>=argc){std::cerr<<"missing value for "<<a<<"\n";std::exit(2);}return std::string(argv[++i]);};
 if(a=="--out")out=val();else if(a=="--web-root")web=val();else if(a=="--ftp-root")ftp=val();else if(a=="--vsftpd-conf")vsftpd=val();else if(a=="--assert-baseline")baseline=val();else if(a=="--json")json=true;else if(a=="--help"){std::cout<<"Read-only StackAlign C++17 host audit\n--out DIR --web-root PATH --ftp-root PATH --vsftpd-conf PATH --json --assert-baseline PATH\n";return 0;}else{std::cerr<<"unknown option: "<<a<<"\n";return 2;}}
 sa::Report r;sa::Evidence e(out);auto ng=sa::check_nginx(r,e,web,ftp);auto j=sa::check_fail2ban(r,e,ng);auto v=sa::check_vsftpd(r,e,vsftpd,j);sa::check_firewall(r,e,j,v);sa::check_filesystem(r,e,web,ftp,ng);sa::check_observability(r,e);
 if(!sa::write_file(out+"/manifest.json",sa::manifest_json(e.items()))||!sa::write_file(out+"/report.json",sa::report_json(r,e.items()))){std::cerr<<"failed to write report/evidence manifest\n";return 2;}
 if(json)std::cout<<sa::report_json(r,e.items());else{std::cout<<"VERDICT: "<<r.verdict()<<"\n";for(auto&f:r.findings)std::cout<<"["<<f.severity<<"] "<<f.id<<" "<<f.layer<<" ("<<f.type<<")\n  key: "<<f.key<<"\n  evidence: "<<f.evidence<<"\n  "<<f.detail<<"\n  fix: "<<f.remediation<<"\n  validate: "<<f.validate<<"\n";for(auto&g:r.insufficient)std::cout<<"[INSUFFICIENT_EVIDENCE] "<<g.layer<<": "<<g.missing<<" -> "<<g.inspect<<"\n";if(!r.passed.empty()){std::cout<<"Passed: ";for(auto&p:r.passed)std::cout<<p<<"; ";std::cout<<"\n";}std::cout<<"Evidence and reports: "<<out<<"/\n";}
 if(!baseline.empty()){auto d=sa::diff_against_baseline(baseline,r);for(auto&m:d.details)std::cerr<<m<<"\n";if(d.regressed){std::cerr<<"baseline result: FAIL\n";return 3;}std::cerr<<"baseline result: pass\n";}
 return verdict_code(r.verdict());
}
