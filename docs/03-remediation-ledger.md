# Remediation Ledger — ljrseals-dev StackAlign, Cycle 1

Ledger state: Open | Owner: TBD (system owner) | Arbiter: TBD (must not be the same person as owner per §10) | Opened: TBD | Re-audit due: TBD

Closure rule: a row closes only when fix applied + validation executed and recorded + layer and adjacent contracts re-audited clean (§6). Verbal confirmation closes nothing.

Severity source: §2 rubric. Severity is not negotiated in the ledger.

---

## F-01 · fail2ban → vsftpd · contract_breach · High

- **Finding:** vsftpd writes logs in xferlog format; the [vsftpd] jail's filter expects native vsftpd format. Bans never fire.
- **Fix:** switch vsftpd to native log format at the jail's log path (disable xferlog standard format, point the log file at the path the jail reads). Alternative: replace the jail's filter with an xferlog-aware one.
- **Compensating control:** if FTP must stay live during the change, restrict FTP reachability to the admin IP at the firewall — this substitutes source restriction for rate-based banning. Requires Arbiter sign-off under §7.
- **Validation (words):** generate one failed FTP login from an authorized test client; replay a sample of the log through the jail's regex tester and confirm at least one match; then confirm a controlled ban appears in the firewall rule listing and that the jail's banned-count increments. Record the sample log line and the tester result.
- **Dependencies:** none. Blocks confidence in F-04 (ban effectiveness).
- **Status:** Open

---

## F-02 · nginx-routing → fail2ban · observability_gap · Medium

- **Finding:** worst-case excess request rate implied by the limit and burst settings may never reach the nginx-limit-req jail's maxretry within findtime. Jail may be decorative.
- **Fix:** choose one — lower maxretry, extend findtime, or tighten the request limit — so that a single abusive client can plausibly cross the threshold inside one window.
- **Compensating control:** none required if the fix tightens rather than loosens. §7 applies: if the fix loosens the request limit, the ban threshold must be tightened in the same change, and the Arbiter signs the pair.
- **Validation (words):** compute excess requests per minute from rate + burst; compare against maxretry and findtime; then, from one authorized local client, drive a controlled burst that stays within the site's own test scope and confirm a ban lands and the jail count increments. Record the arithmetic and the observed ban.
- **Dependencies:** validate after F-04 (ban path must be proven effective first).
- **Status:** Open

---

## F-03 · vsftpd → edge-firewall · contract_breach · High

- **Finding:** vsftpd's passive port range is not matched by a firewall allow rule. Passive transfers fail or silently force active mode.
- **Fix:** add a firewall allow for exactly the declared passive range, scoped to the admin IP/CIDR only. Do not open the range to the internet.
- **Compensating control:** if the range must remain closed during a transition, disable FTP and treat it as unavailable; do not leave it half-open. Arbiter sign-off under §7 because this removes a capability.
- **Validation (words):** perform one passive-mode transfer from the authorized admin client; confirm the data channel negotiated a port inside the declared range; confirm no firewall rule for the range is wider than the admin CIDR. Record the port observed and the rule scope.
- **Dependencies:** none. Must land with F-01 if FTP is in use.
- **Status:** Open

---

## F-04 · edge-firewall → fail2ban · misalignment · Medium

- **Finding:** ban action targets the UFW toolchain; ban rules may be inserted after (or shadowed by) the default-deny policy, making bans cosmetic.
- **Fix:** either switch the ban action to a direct iptables multiport form, or prove UFW inserts the ban chain ahead of default-deny.
- **Compensating control:** if the ban action cannot be changed, add an independent detection alert on repeated auth failures (feeds F-07) so an unbanned attacker is at least visible. Arbiter sign-off under §7.
- **Validation (words):** apply a controlled ban to a throwaway address you control; inspect the firewall rule listing with line numbers; confirm the ban rule precedes the default-deny rule. If shadowed, change the ban action and repeat. Record the rule listing excerpt.
- **Dependencies:** must be closed before F-02 validation is meaningful.
- **Status:** Open · Possible [CONTESTED] — if the Prover produces tier-1 runtime evidence that ordering is already correct, downgrade per §5 and mark [CONTESTED] until re-validated.

---

## F-05 · nginx-tls · observability_gap · Medium

- **Finding:** HTTPS is enforced by redirect but no HSTS header is sent; first-visit downgrade and cookie leakage remain possible.
- **Fix:** add an HSTS header with a long max-age and subdomain coverage — only after confirming every subdomain serves HTTPS.
- **Compensating control:** none. §7 forbids adding HSTS with includeSubDomains while any subdomain is HTTP-only.
- **Validation (words):** confirm every hostname under the parent domain resolves to an HTTPS listener; then request the site and confirm the header is present on a successful response; confirm no redirect path from HTTP can land without it. Record the hostname inventory and the header observed.
- **Dependencies:** hostname inventory is a prerequisite; without it this row cannot close.
- **Status:** Open

---

## F-06 · filesystem → nginx-routing · contract_breach · High if confirmed

- **Finding (conditional):** the /ftp/ deny rule in nginx is only sound if no symlink, alias, or alternate root reaches FTP content. If one exists, the deny is bypassable.
- **Fix:** if a bridge exists — relocate FTP storage outside the web root, remove symlinks, and delete any alias directive in the loaded configuration pointing at FTP storage. If none exists — no fix; close as no-finding.
- **Compensating control:** none. This row gates the validity of layer 3's deny rule, so a workaround is not acceptable.
- **Validation (words):** inspect the web root for symlinks and resolve the real path of every one; search the loaded configuration for alias directives; confirm every resolved path stays inside the web root. Record the inventory (or its emptiness) and the loaded-config search result.
- **Dependencies:** blocks confidence in layer 3. F-06 must resolve before the routing layer can be marked Verified.
- **Status:** Open — [BLOCKED] pending evidence (§4). Cannot be assigned severity above Medium until the inventory is recorded.

---

## F-07 · observability · observability_gap · Medium

- **Finding:** no evidence that a ban spike or a 403/401 spike reaches a human. Every upstream control is undetectable if it fails.
- **Fix:** define two alerts — one on fail2ban ban-rate or banned-count threshold, one on nginx 401/403 rate — both routed to a named human with a response expectation.
- **Compensating control:** none; this row exists to compensate for other rows and cannot be compensated itself.
- **Validation (words):** inject a synthetic spike (replay log lines into the parsing path, or a controlled authorized burst) and confirm the alert fires and reaches the named recipient within one rotation window. Record the recipient, timestamp, and delivery evidence.
- **Dependencies:** depends on F-01 and F-04 producing real ban events; if those are open, validate the 403 alert path first.
- **Status:** Open

---

## Open Questions Register (not findings, per §4)

| ID | Question | Owner | Artifact needed | Blocks | Deadline |
|----|----------|-------|-----------------|--------|----------|
| Q-01 | Is FTP actually required in production, or is it legacy? | system owner | written answer | F-01, F-03 | TBD |
| Q-02 | Is the admin IP static, or does it need a CIDR/VPN scope? | system owner | network doc | F-03, F-04 | TBD |
| Q-03 | Is there a second nginx config source (conf.d, includes) that could override TLS or routing? | nginx admin | loaded-config dump | F-05, F-06 | TBD |
| Q-04 | Who owns alerts and what is the response window? | ops | owner on-call doc | F-07 | TBD |

---

## Compensating-Control Register (§7 sign-offs)

| Ref | Change | Control removed | Compensating control | Arbiter sign-off | Expiry |
|-----|--------|-----------------|----------------------|------------------|--------|
| C-01 (F-01) | format switch deferred | rate-based FTP banning | firewall scoping of FTP to admin IP | TBD | TBD |
| C-02 (F-02) | request limit loosened | rate limiting strength | ban threshold tightened same change | TBD | TBD |
| C-03 (F-04) | ban action unchanged | effective banning | detection alert on auth-failure rate | TBD | TBD |
| C-04 (F-03) | FTP disabled | FTP availability | none — capability intentionally removed | TBD | TBD |

No compensating control is active until the Arbiter column is filled.

---

## Closure Checklist (applies to every row)

1. Config diff or runtime state attached to the row.
2. Validation step executed; result and artifact reference recorded.
3. Layer re-audited: Policy-vs-Enforcement and Adjacent-Layer Contract tests pass.
4. Any §7 compensating control either retired or given an expiry.
5. Arbiter countersigns; row moves to Closed.

Rows that fail step 3 return to Open and increment their attempt count.

---

## Ledger Summary

| Count | Value |
|-------|-------|
| Open | 7 |
| Closed | 0 |
| Blocked | 1 (F-06) |
| Contested | 0 (F-04 pending) |
| High | 3 (F-01, F-03, F-06) |
| Medium | 4 (F-02, F-04, F-05, F-07) |
| Critical | 0 |

Verdict carried from the audit: **Conditionally Aligned** — no critical finding, but three High-severity contract breaches on the auth/data boundary (FTP logging, passive range, possible path bridge) mean the FTP path should be treated as unverified until F-01, F-03, and F-06 close.

---

## Suggested execution order

1. F-06 first — it's cheap (inventory only) and it either closes as no-finding or reveals a High that changes everything downstream.
2. F-01 + F-03 together — both are on the FTP boundary; fixing one without the other leaves FTP either unlogged or unreachable.
3. F-04 — needed before F-02 can be validated.
4. F-02 — arithmetic first, then controlled burst.
5. F-07 — wire alerts once real ban events exist.
6. F-05 — last, gated on the subdomain inventory in Q-03.
