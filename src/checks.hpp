#pragma once
#include "report.hpp"
#include "evidence.hpp"
#include <map>
namespace sa {
using JailValues=std::map<std::string,std::map<std::string,std::string>>;
struct NginxFacts { bool available=false,limit_conn=false; std::string rate,level="error"; std::vector<std::string> error_logs,htpasswd_paths; };
struct VsftpdFacts { bool available=false,syslog=false,native_log=false; std::string log_file,passive_min,passive_max; };
NginxFacts check_nginx(Report&,Evidence&,const std::string&web_root,const std::string&ftp_root);
JailValues check_fail2ban(Report&,Evidence&,const NginxFacts&);
VsftpdFacts check_vsftpd(Report&,Evidence&,const std::string&config_path,const JailValues&);
void check_firewall(Report&,Evidence&,const JailValues&,const VsftpdFacts&);
void check_filesystem(Report&,Evidence&,const std::string&web_root,const std::string&ftp_root,const NginxFacts&);
void check_observability(Report&,Evidence&);
}
