# CLI Security Alert Format

## Purpose

Use high-visibility terminal-style alerts for security findings, similar in visual urgency to antivirus threat alerts. The style must not imply malware detection unless malware evidence was actually found. Alerts are evidence-bound: do not emit a confirmed threat, exposure, or clean verdict without supporting evidence.

## Alert levels

- **CRITICAL THREAT** — confirmed critical vulnerability or severe exposure with supporting evidence. Use only when the finding meets the harness arbiter's evidence threshold.
- **HIGH RISK** — confirmed unsafe condition or high-severity patch/configuration gap, but the evidence does not justify Critical.
- **WARNING** — a plausible concern, incomplete validation, or a condition needing follow-up.
- **SCAN INCOMPLETE** — required evidence is unavailable, a check was not run, or the host could not be inspected.
- **VERIFIED CLEAN** — all explicitly defined checks passed with sufficient evidence. This is not a claim of zero vulnerabilities.

## Alert template

```text
╔══════════════════════════════════════════════════════════╗
║ STACKALIGN SECURITY MONITOR :: <SCAN NAME>            ║
╚══════════════════════════════════════════════════════════╝

[<LEVEL>] <SHORT ALERT TITLE>
------------------------------------------------------------
Target      : <component / service / package>
Platform    : <distribution and version, if evidenced>
Signature   : <advisory, control ID, or finding key>
Observed    : <exact observed value, or UNKNOWN>
Expected    : <fixed value or control contract>
Evidence    : <artifact path, command output, or evidence ID>
------------------------------------------------------------

<brief evidence-backed explanation>

[SCAN] Package status    : <status>
[SCAN] Runtime state     : <status>
[SCAN] Network exposure  : <status>
[SCAN] Verification     : <status>

ACTION REQUIRED: <specific next step or NONE>
System changes          : NONE (unless separately authorized)
```

## Database example — unverified package state

```text
╔══════════════════════════════════════════════════════════╗
║ STACKALIGN SECURITY MONITOR :: DATABASE SCAN          ║
╚══════════════════════════════════════════════════════════╝

[SCAN INCOMPLETE] DATABASE PATCH STATUS UNKNOWN
------------------------------------------------------------
Target     : MariaDB / MySQL / MySQL Shell
Platform   : UNKNOWN
Signature  : November 2026 vendor advisories
Observed   : Installed RPMs not yet inventoried
Evidence   : No host package inventory supplied
------------------------------------------------------------

Package-level advisory comparison is pending.
Vulnerability and exposure status cannot be confirmed.

[SCAN] RPM inventory       : NOT VERIFIED
[SCAN] Service state       : NOT VERIFIED
[SCAN] Network exposure    : NOT VERIFIED
[SCAN] Advisory comparison: PENDING

ACTION REQUIRED: PROVIDE PACKAGE EVIDENCE
System changes             : NONE
```

## Database example — evidence of vulnerable package

Only populate this example after confirming the package identity and vendor advisory applicability. Preserve the full RPM NEVRA, including epoch and release, and cite the distribution advisory.

```text
╔══════════════════════════════════════════════════════════╗
║ STACKALIGN SECURITY MONITOR :: DATABASE SCAN          ║
╚══════════════════════════════════════════════════════════╝

[HIGH RISK] DATABASE SECURITY UPDATE REQUIRED
------------------------------------------------------------
Target     : <RPM name>
Platform  : <EL9 distribution>
Signature : <vendor advisory / CVE>
Observed  : <installed full NEVRA>
Expected  : <vendor fixed package NEVRA>
Evidence  : <evidence reference>
------------------------------------------------------------

Installed package is below the vendor's fixed build.
This is a package finding; internet reachability is not
implied by this alert.

[SCAN] RPM inventory       : VERIFIED
[SCAN] Advisory comparison: AFFECTED
[SCAN] Runtime state       : <VERIFIED / UNVERIFIED>
[SCAN] Network exposure   : <VERIFIED / UNVERIFIED>

ACTION REQUIRED: REVIEW VENDOR UPDATE AND CHANGE PLAN
System changes             : NONE
```

## Evidence and wording rules

1. Missing evidence is **SCAN INCOMPLETE** / **UNVERIFIED**, never **VERIFIED CLEAN**.
2. A vulnerable package alert does not by itself assert public reachability.
3. A listening socket alert must report the exact observed address; distinguish loopback, specific interfaces, wildcard IPv4, and wildcard IPv6.
4. A service being active does not prove a port is externally reachable. Firewall and network path evidence are separate checks.
5. `mysqldump`, `mysql`, and `mysqlsh` package ownership must be determined independently; client tools are not proof that a server daemon is installed.
6. Do not fabricate CVE IDs, advisory numbers, versions, host outputs, or scan results.
7. `VERIFIED CLEAN` means only the named checks passed, and must list scope.
8. Alerts are informational output. They do not automatically remediate, install, restart, block, or modify services.
9. A command recommendation must be clearly separated from commands that have actually been executed.
10. No "virus detected" wording unless malware detection was actually performed and evidenced.

## Reusable CLI labels

- `[CRITICAL THREAT]`
- `[HIGH RISK]`
- `[WARNING]`
- `[SCAN INCOMPLETE]`
- `[VERIFIED CLEAN]`

