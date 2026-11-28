# Cycle 1 Re-Audit Sheet — ljrseals-dev StackAlign

Purpose: convert the Cycle 1 audit into a fill-in-the-blanks exercise. Each blank is answered from evidence, not memory. Status vocabulary is fixed: Verified / Suspect / Unverified / Open question. Nothing else is accepted.

Cycle: 1 → 2 · Re-audit date: ______ · Auditor: ______ · Arbiter: ______ · Evidence pack ref: ______

---

## How to fill this sheet

1. One pass per layer, in order. Do not skip ahead — layer N+1's evidence depends on layer N being resolved.
2. For every blank, write the artifact reference (file path, command output label, log line ID) next to the answer. An answer without an artifact is not an answer.
3. If evidence contradicts the Cycle 1 finding, apply Arbiter §3 precedence and mark [CONTESTED] rather than silently flipping.
4. If evidence is absent, write UNVERIFIED — do not write Verified.
5. A row is complete only when Status, Artifact ref, and Notes are all filled.

---

## Section A — Layer Re-Audit

### A1 · edge-firewall

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| Default-deny inbound confirmed | Suspect |  | ufw status verbose → ______ |  |
| 22/80/443 allowed, nothing else | Assumed |  | rule listing → ______ |  |
| Passive range 40000–40100 scoped to admin CIDR only | Breach (F-03) |  | rule listing → ______ | F-03 closure evidence |
| Ban rules precede default-deny | Suspect (F-04) |  | iptables -L -n --line-numbers → ______ | F-04 closure evidence |
| Admin IP is static or documented CIDR | Unvalidated |  | Q-02 answer → ______ |  |

A1 layer status: ______
Adjacent contracts owned: 1→2, 1→4

---

### A2 · nginx-tls

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| 80→443 redirect in a dedicated server block | Assumed |  | loaded config → ______ |  |
| TLS 1.2+ enforced, no downgrade override | Assumed |  | nginx -T → ______ | Q-03 |
| Cert covers every hostname in use | Unvalidated |  | hostname inventory → ______ |  |
| HSTS header present on success response | Gap (F-05) |  | response headers → ______ | F-05 closure evidence |
| No conflicting conf.d override | Open (Q-03) |  | nginx -T diff → ______ |  |

A2 layer status: ______
Adjacent contracts owned: 2→3

---

### A3 · nginx-routing

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| /ftp/ denied via ^~ location | Suspect |  | nginx -T → ______ | gated by A6 |
| /pdf/ requires auth | Assumed |  | config + perms → ______ |  |
| .htpasswd-pdf is root:www-data 640 | Unvalidated |  | ls -l → ______ |  |
| Warning page reachable only via error_page | Suspect |  | config + direct request → ______ | F-05 / layer 3 contract |
| limit_req threshold can plausibly reach jail | Gap (F-02) |  | arithmetic → ______ | F-02 closure evidence |
| No alias directive reaches FTP storage | Unverified |  | nginx -T search → ______ | gated by A6 |

A3 layer status: ______
Adjacent contracts owned: 3→4, 6→3

---

### A4 · fail2ban

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| [vsftpd] filter matches real log format | Breach (F-01) |  | regex tester result → ______ | F-01 closure evidence |
| [nginx-http-auth] fires on failed auth | Assumed |  | jail count → ______ |  |
| [nginx-limit-req] fires on excess | Gap (F-02) |  | jail count → ______ | needs A4 ban path first |
| banaction produces effective block | Suspect (F-04) |  | test ban → ______ | F-04 closure evidence |
| Banned-count increments after test | Unverified |  | fail2ban-client status → ______ |  |

A4 layer status: ______
Adjacent contracts owned: 4→1, 4→5

---

### A5 · vsftpd

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| Log format matches jail expectation | Breach (F-01) |  | config + sample line → ______ |  |
| Log path equals jail logpath | Assumed |  | cross-ref → ______ |  |
| Passive range matches firewall allow | Breach (F-03) |  | config → ______ |  |
| TLS-only, no anonymous | Assumed |  | config → ______ |  |
| Chroot enforced, root not writable | Assumed |  | config + perms → ______ |  |
| FTP required in production | Open (Q-01) |  | owner answer → ______ | gates F-01/F-03 scope |

A5 layer status: ______
Adjacent contracts owned: 5→1, 5→4, 5→6

---

### A6 · filesystem

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| FTP root outside web root | Unverified |  | realpath both → ______ | gates A3 deny |
| No symlink bridges web root to FTP | Conditional (F-06) |  | find -type l → ______ | F-06 closure evidence |
| No alias in loaded config reaches /srv/… | Unverified |  | nginx -T → ______ |  |
| autoindex off on relevant locations | Unverified |  | config → ______ |  |

A6 layer status: ______
Adjacent contracts owned: 6→3 (primary)

A6 gate rule: if any of the first three rows is Suspect or Unverified, A3's /ftp/ deny row cannot be marked Verified. Record the gate state here: ______

---

### A7 · observability

| Check | Cycle 1 status | Cycle 2 answer | Artifact ref | Notes |
|-------|----------------|----------------|--------------|-------|
| logrotate covers nginx/vsftpd/fail2ban | Assumed |  | logrotate config → ______ |  |
| Rotation doesn't delete before jail reads | Unvalidated |  | rotate config + jail timing → ______ |  |
| Ban-spike alert exists and fires | Gap (F-07) |  | alert test → ______ | F-07 closure evidence |
| 403/401-spike alert exists and fires | Gap (F-07) |  | alert test → ______ |  |
| Named human owns alerts | Open (Q-04) |  | on-call doc → ______ |  |

A7 layer status: ______
Adjacent contracts owned: 7→all

---

## Section B — Adjacent-Contract Re-Test

For each pair, compare the actual output of layer N against the actual expected input of layer N+1. Answer with match / mismatch / ambiguous.

| Contract | Cycle 1 | Cycle 2 result | Evidence | If mismatch → finding |
|----------|---------|----------------|----------|-----------------------|
| 1→2 (ports reachable, TLS terminates) | Match (assumed) |  |  |  |
| 2→3 (TLS → routing server block) | Match |  |  |  |
| 3→4 (auth/limit failures in filter format) | Suspect |  |  | F-02 |
| 4→5 (vsftpd log parseable) | Breach |  |  | F-01 |
| 5→1 (passive range open) | Breach |  |  | F-03 |
| 5→6 (chroot root outside web root) | Unverified |  |  | F-06 |
| 6→3 (deny not bypassable) | Unverified |  |  | F-06 |
| 7→all (failures observable) | Gap |  |  | F-07 |

Contracts resolved: ___ / 8 · Contested: ___ · Ambiguous: ___

---

## Section C — Finding Closure Verification

For each Cycle 1 finding, confirm the three closure criteria from Ledger §6. A finding closes only if all three columns read yes.

| ID | Severity | Fix applied? | Validation executed? | Adjacent contracts re-tested clean? | Status |
|----|----------|--------------|----------------------|-------------------------------------|--------|
| F-01 | High |  |  |  |  |
| F-02 | Medium |  |  |  |  |
| F-03 | High |  |  |  |  |
| F-04 | Medium |  |  |  |  |
| F-05 | Medium |  |  |  |  |
| F-06 | High (cond.) |  |  |  |  |
| F-07 | Medium |  |  |  |  |

Closed: ___ · Reopened: ___ · Still open: ___ · Blocked: ___

If a finding is Reopened, record the reason: ______

---

## Section D — Open Questions Resolution

| ID | Question | Answered? | Answer ref | Effect on findings |
|----|----------|-----------|------------|--------------------|
| Q-01 | Is FTP required? |  |  | F-01, F-03 scope |
| Q-02 | Admin IP static or CIDR/VPN? |  |  | F-03, F-04 |
| Q-03 | Second nginx config source? |  |  | F-05, F-06 |
| Q-04 | Alert owner and response window? |  |  | F-07 |

Unanswered questions carry forward to Cycle 3 with a new deadline.

---

## Section E — Compensating-Control Retirement

A compensating control from the Ledger that was tied to an open finding must be retired when that finding closes, or given a new expiry with Arbiter sign-off (§7).

| Ref | Tied to | Still needed? | Retired / expired on | Arbiter sign-off |
|-----|---------|---------------|----------------------|------------------|
| C-01 | F-01 |  |  |  |
| C-02 | F-02 |  |  |  |
| C-03 | F-04 |  |  |  |
| C-04 | F-03 |  |  |  |

Active compensating controls at end of cycle: ___ (any active control keeps the verdict at Conditionally Aligned at best)

---

## Section F — Cycle Verdict

Compute mechanically. Do not argue.

| Rule | Condition | Met? |
|------|-----------|------|
| Critical present? | Any critical finding open → Misaligned |  |
| High present? | Any high finding open → Conditionally Aligned |  |
| Active compensating control? | Any active → Conditionally Aligned |  |
| Open question blocking a High? | Any → Conditionally Aligned |  |
| All contracts match, all findings closed, no active controls → Aligned |  |  |

Cycle 2 verdict: ________________

Verdict justification (one paragraph, cite findings and contracts):

---

## Section G — Sign-Off

| Role | Name | Signature | Date |
|------|------|-----------|------|
| Auditor |  |  |  |
| Prover |  |  |  |
| Arbiter (must differ from owner, §10) |  |  |  |
| System owner (required only if any High remains open, §8) |  |  |  |

Next re-audit due: ______ · Carry-forward items: ______

---

## Section H — Carry-Forward Summary

| Category | Count | IDs |
|----------|-------|-----|
| Open findings |  |  |
| Blocked findings |  |  |
| Contested findings |  |  |
| Open questions |  |  |
| Active compensating controls |  |  |
| New findings this cycle |  |  |

---

Filling note: Sections A and B are the audit; Sections C–E are bookkeeping; Section F is arithmetic. If Section F's verdict disagrees with the narrative in Section G, the arithmetic wins — the narrative is rewritten to match, not the other way around.
