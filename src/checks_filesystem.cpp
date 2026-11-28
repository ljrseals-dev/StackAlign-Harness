#include "check_helpers.hpp"
namespace sa {
void check_filesystem(Report&r,Evidence&e,const std::string&web,const std::string&ftp,const NginxFacts&ng){
 namespace fs=std::filesystem;if(!fs::is_directory(web)){r.need("filesystem","web root "+web+" missing",web);return;}auto wr=check::real(web),fr=check::real(ftp);if(!fs::is_directory(ftp))r.need("filesystem","FTP root "+ftp+" missing",ftp);
 if(fr==wr||fr.rfind(wr+"/",0)==0||wr.rfind(fr+"/",0)==0)check::add(r,"filesystem","contract_breach","high","FTP root vs web root","filesystem",fr+" and "+wr+" overlap.","move FTP root outside web root","compare canonical paths");
 std::vector<std::string>links,bridges;std::error_code ec;for(fs::recursive_directory_iterator i(web,fs::directory_options::skip_permission_denied,ec),end;i!=end;i.increment(ec)){if(ec){ec.clear();continue;}if(i->is_symlink(ec)){auto p=i->path().string(),t=check::real(p);links.push_back(p+" -> "+t);if(t==fr||t.rfind(fr+"/",0)==0)bridges.push_back(p);}}
 std::string blob;for(auto&l:links)blob+=l+"\n";e.add("symlinks",blob.empty()?"(none)":blob,"recursive walk "+web);
 for(auto&b:bridges)check::add(r,"filesystem->nginx-routing","contract_breach","high","symlink "+b,"symlinks","Symlink from web root into FTP tree.","remove symlink","inspect symlinks under web root");
 if(!links.empty()&&bridges.empty())r.ok(std::to_string(links.size())+" symlink(s) under web root, none reach FTP root");if(links.empty())r.ok("no symlinks under web root");
 auto paths=ng.htpasswd_paths;if(paths.empty())paths.push_back("/etc/nginx/.htpasswd-pdf");std::set<std::string>unique(paths.begin(),paths.end());for(auto&p:unique){struct stat st{};if(::stat(p.c_str(),&st)!=0){r.need("nginx-routing","auth_basic_user_file "+p+" does not exist","ls -l "+p);continue;}if(st.st_mode&0027)check::add(r,"nginx-routing","safety_risk","medium",p,"filesystem","mode permits group write or world access","chown root:web-group and chmod 640","ls -l "+p);}
}
}
