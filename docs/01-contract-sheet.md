# Populated Contract Sheet — ljrseals-dev StackAlign

Status vocabulary: Verified (evidence inspected and matches), Suspect (evidence suggests mismatch), Unverified (artifact not yet inspected), Open question (ambiguous, needs owner decision).

---

## Layer 1 · edge-firewall (UFW)

| Field | Content |
|-------|---------|
| Promise to next layer | Only 22/80/443 reach the host from the internet; FTP passive range 40000–40100 reachable only from the admin IP; fail2ban ban rules take effect. |
| Enforcement key | ufw default deny incoming + explicit allow rules + rule insertion order |
| Evidence artifact | ufw status verbose, /etc/ufw/user.rules, iptables -L -n --line-numbers after a controlled test ban |
| Status | Suspect — ban-ordering contract with fail2ban unproven |
| Assumptions needing validation | (a) UFW evaluates fail2ban chains before default-deny; (b) passive range allowed; (c) admin IP is static or in a documented CIDR |

## Layer 2 · nginx-tls

| Field | Content |
|-------|---------|
| Promise to layer 3 | All traffic arrives as HTTPS on 443; no plaintext reaches routing; no downgrade path. |
| Enforcement key | return 301 https://… in the :80 block; ssl_protocols TLSv1.2 TLSv1.3; HSTS header |
| Evidence artifact | site conf, nginx -T, local openssl s_client handshake |
| Status | Suspect — TLS enforced, HSTS absent (Medium) |
| Assumptions needing validation | (a) cert covers all hostnames in use; (b) no ssl_protocols override in a conflicting conf.d file; (c) redirect happens in a separate server block, not a location |

## Layer 3 · nginx-routing

| Field | Content |
|-------|---------|
| Promise to layer 4 | /ftp/ unreachable by any URI; /pdf/ requires auth; warning page served only via error_page; rate limits applied and logged in a fail2ban-parseable format. |
| Enforcement key | location ^~ /ftp/ { deny all; }; auth_basic + auth_basic_user_file; internal on warning; limit_req/limit_conn |
| Evidence artifact | nginx -T, perms on /etc/nginx/.htpasswd-pdf, find /var/www/ljrseals-dev -type l -ls |
| Status | Suspect — deny rule correctness is contingent on layer 6 |
| Assumptions needing validation | (a) no alias/symlink/root reaches FTP files; (b) .htpasswd-pdf is root:www-data 640; (c) limit_req excess rate can actually reach the fail2ban threshold |

## Layer 4 · fail2ban

| Field | Content |
|-------|---------|
| Promise to layer 1 | A ban in any jail becomes an effective firewall block. |
| Enforcement key | jail.local per-jail logpath/filter/maxretry/findtime/banaction; filter regexes |
| Evidence artifact | fail2ban-client status \<jail\>, fail2ban-regex \<sample\> \<filter\>, iptables -L -n during a test ban |
| Status | Suspect — two independent contract risks |
| Assumptions needing validation | (a) vsftpd log format matches filter (F-01); (b) nginx-limit-req threshold reachable (F-02); (c) banaction=ufw not shadowed (F-04) |

## Layer 5 · vsftpd

| Field | Content |
|-------|---------|
| Promise to layer 4 | Every login attempt and failure is written to the log path the jail reads, in a parseable format. |
| Promise to layer 1 | Passive transfers use exactly 40000–40100. |
| Enforcement key | xferlog_std_format, vsftpd_log_file, pasv_min_port/pasv_max_port, ssl_enable, chroot_local_user, anonymous_enable=NO |
| Evidence artifact | /etc/vsftpd.conf, a sample log line, one local passive-mode transfer |
| Status | Suspect — xferlog/format mismatch (F-01); passive range vs firewall (F-03) |
| Assumptions needing validation | (a) log format matches filter; (b) allow_writeable_chroot=NO and chroot root is not writable; (c) TLS cert path valid |

## Layer 6 · filesystem

| Field | Content |
|-------|---------|
| Promise to layer 3 | No path, alias, or symlink under the web root resolves to FTP content. |
| Enforcement key | Root separation (/var/www/ljrseals-dev vs /srv/ljrseals-dev-ftp), ownership/permissions, absence of symlinks |
| Evidence artifact | find /var/www/ljrseals-dev -type l -ls, ls -ld on both roots, realpath on any suspicious entry |
| Status | Unverified — this is the load-bearing assumption for layer 3's deny rule |
| Assumptions needing validation | (a) no symlink bridging roots; (b) no alias directive in nginx -T output pointing at /srv/…; (c) autoindex off |

## Layer 7 · observability

| Field | Content |
|-------|---------|
| Promise to all layers | Any failure in layers 1–6 is detectable within one log-rotation window and reaches a human. |
| Enforcement key | logrotate coverage, journald retention, fail2ban status checks, alert destination |
| Evidence artifact | /etc/logrotate.d/* for nginx/vsftpd/fail2ban, journalctl --disk-usage, alert rule config |
| Status | Suspect — no evidence of an alert on ban-spike or 403-spike (Observability gap) |
| Assumptions needing validation | (a) rotation doesn't delete logs before fail2ban reads them; (b) someone owns the alert; (c) the warning page's 403s are counted |

---

## Adjacent-layer contract matrix

| Contract | Promise | Expected input | Failure mode if broken | Status |
|----------|---------|----------------|------------------------|--------|
| 1 → 2 | 80/443 reachable | nginx listening | Site unreachable or plaintext leak | Match (assumed) |
| 2 → 3 | Requests arrive as HTTP after TLS | Routing server block | Redirect loop or plaintext bypass | Match if redirect is a separate block |
| 3 → 4 | Auth/limit failures land in error.log in filter format | fail2ban nginx-http-auth, nginx-limit-req | Jails idle; brute force unbanned | Suspect (F-02) |
| 4 → 5 | vsftpd log parseable by filter | [vsftpd] jail | FTP brute force unbanned | Breach (F-01) |
| 5 → 1 | Passive range open | UFW allow rule | Transfers fail or force active mode | Breach (F-03) |
| 5 → 6 | Chroot root outside web root | Path separation | FTP files served over HTTPS | Unverified (F-06) |
| 6 → 3 | Deny rule cannot be bypassed | No symlink/alias | /ftp/ content exposed | Unverified (F-06) |
| 7 → all | Failures observable | Logs rotated, alerts fire | Silent failure | Gap (F-07) |

---

## Finding Register (carried forward from the audit)

| ID | Layer | Type | Severity | One-line evidence |
|----|-------|------|----------|-------------------|
| F-01 | 4→5 | contract_breach | High | xferlog_std_format=YES vs filter expecting vsftpd format |
| F-02 | 3→4 | observability_gap | Medium | limit_req excess rate may never reach maxretry within findtime |
| F-03 | 5→1 | contract_breach | High | Passive range 40000–40100 not matched by a UFW allow rule |
| F-04 | 1→4 | misalignment | Medium | banaction=ufw rule ordering unproven |
| F-05 | 2 | observability_gap | Medium | HSTS absent |
| F-06 | 6→3 | contract_breach | High (if confirmed) | Symlink/alias path from web root to FTP root |
| F-07 | 7 | observability_gap | Medium | No alert on ban-spike or 403-spike |

**Note:** These findings illustrate the harness. They are **not** findings against any real host until a live audit is run.
