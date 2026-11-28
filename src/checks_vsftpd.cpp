#include "check_helpers.hpp"
namespace sa {
VsftpdFacts check_vsftpd(Report&r,Evidence&e,const std::string&path,const JailValues&jails){
 VsftpdFacts f;auto v=check::kv(path);if(!check::readable(path)){r.need("vsftpd","vsftpd.conf not readable (is vsftpd installed? run as root)",path);return f;}
 f.available=true;e.add("vsftpd.conf",check::read_file(path),path);
 if(check::yes(v,"anonymous_enable",true))check::add(r,"vsftpd","misalignment","high","anonymous_enable","vsftpd.conf","Anonymous FTP is not disabled (default is YES).","anonymous_enable=NO","grep -E '^anonymous_enable' "+path);
 if(!check::yes(v,"ssl_enable"))check::add(r,"vsftpd","misalignment","high","ssl_enable","vsftpd.conf","TLS is not enabled; credentials travel in clear.","ssl_enable=YES with a real cert","openssl s_client -starttls ftp -connect HOST:21");
 else{
  for(auto k:{"force_local_logins_ssl","force_local_data_ssl"})if(!check::yes(v,k,true))check::add(r,"vsftpd","misalignment","high",k,"vsftpd.conf",std::string(k)+" is not YES; plaintext fallback allowed.",std::string(k)+"=YES","attempt plain FTP login; it must be refused");
  for(auto k:{"ssl_sslv2","ssl_sslv3","ssl_tlsv1","ssl_tlsv1_1"})if(check::yes(v,k,std::string(k)=="ssl_tlsv1"))check::add(r,"vsftpd","misalignment","medium",k,"vsftpd.conf",std::string(k)+" is not disabled; TLS floor is not 1.2.",std::string(k)+"=NO and ssl_tlsv1_2=YES","openssl s_client -tls1 -starttls ftp -connect HOST:21 (must fail)");
  if(!v.count("rsa_cert_file"))check::add(r,"vsftpd","unvalidated_assumption","medium","rsa_cert_file","vsftpd.conf","No rsa_cert_file set; distro self-signed default may be in use.","configure a real certificate","inspect certificate issuer with openssl");
 }
 if(!check::yes(v,"chroot_local_user"))check::add(r,"vsftpd","misalignment","high","chroot_local_user","vsftpd.conf","Local users are not chrooted.","chroot_local_user=YES","log in and verify pwd stays inside jail");
 if(check::yes(v,"allow_writeable_chroot"))check::add(r,"vsftpd","safety_risk","medium","allow_writeable_chroot","vsftpd.conf","Writable chroot root weakens the jail.","allow_writeable_chroot=NO; use writable subdirectory","inspect chroot directory permissions");
 bool std=check::yes(v,"xferlog_std_format"),xfer=check::yes(v,"xferlog_enable",true),dual=check::yes(v,"dual_log_enable"),proto=check::yes(v,"log_ftp_protocol");
 f.syslog=check::yes(v,"syslog_enable");f.log_file=v.count("vsftpd_log_file")?v["vsftpd_log_file"]:"/var/log/vsftpd.log";f.native_log=!f.syslog&&((xfer&&!std)||dual||proto);
 f.passive_min=v["pasv_min_port"];f.passive_max=v["pasv_max_port"];
 auto ji=jails.find("vsftpd");if(ji==jails.end())r.need("fail2ban","vsftpd jail not found in fail2ban-client status","fail2ban-client status; /etc/fail2ban/jail.local");
 else if(f.syslog)check::add(r,"fail2ban->vsftpd","contract_breach","high","vsftpd.conf syslog_enable=YES","vsftpd.conf","vsftpd logs to syslog; jail reads files.","syslog_enable=NO or journal-based jail","validate fail2ban log backend");
 else if(!f.native_log)check::add(r,"fail2ban->vsftpd","contract_breach","high","xferlog_std_format / vsftpd_log_file","vsftpd.conf","No native-format vsftpd log is written; jail cannot reliably detect failed logins.","xferlog_enable=YES, xferlog_std_format=NO","fail2ban-regex sample vsftpd");
 else if(!check::logpath(ji->second.count("logpath")?ji->second.at("logpath"):"",f.log_file))check::add(r,"fail2ban->vsftpd","contract_breach","high","jail logpath vs vsftpd_log_file="+f.log_file,"fail2ban.vsftpd","Jail logpath does not match vsftpd log file.","make jail logpath match vsftpd_log_file","fail2ban-client get vsftpd logpath");
 else{r.ok("vsftpd native log "+f.log_file+" matches jail logpath");if(std::filesystem::exists(f.log_file)){auto out=sh("fail2ban-regex "+f.log_file+" vsftpd",60);if(!out.empty())e.add("fail2ban-regex.vsftpd",out,"fail2ban-regex "+f.log_file+" vsftpd");}}
 return f;
}
}
