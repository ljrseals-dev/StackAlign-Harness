#include "checks.hpp"
namespace sa {void check_vsftpd(Report&r,Evidence&,const std::string&){r.need("vsftpd","C++ vsftpd checks are not ported yet; no parity claim","inspect /etc/vsftpd.conf");}}
