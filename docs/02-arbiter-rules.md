# Arbiter's Dispute-Resolution Rules — ljrseals-dev StackAlign

## §1 Evidence hierarchy

Findings must cite evidence at tier 1–3. Tier 4–6 only support open questions.

1. Live runtime state (iptables -L, fail2ban-client status, nginx -T as loaded)
2. Configuration files on disk
3. Service status and version output
4. Log samples
5. Operator statement
6. Assumption / inference

## §2 Severity rubric (mechanical, not argued)

| Severity | Condition |
|----------|-----------|
| Critical | Control fails open and is internet-reachable and failure is unobservable. All three required. |
| High | A claimed security control is not enforced (contract breach), or a failure on an authentication/data boundary is silent. |
| Medium | Control enforced but unobservable, or contract is brittle/ambiguous, or defense-in-depth layer missing. |
| Low | Documentation, UX confusion, cosmetic drift. |

Arbiter applies the rubric row-by-row. If two rows conflict, the higher row wins — no negotiation.

## §3 Precedence when configs contradict

1. Runtime over file — what the service actually loaded beats what the file says.
2. Specific over general — a location ^~ beats a regex location; a per-jail setting beats [DEFAULT].
3. Deny over allow — if one layer denies and another permits the same path/port, the audit treats the exposure as live until proven otherwise.
4. Fail-closed over fail-open — when failure mode is ambiguous, assume fail-open for severity purposes.
5. Newer timestamp wins — only within the same tier; never overrides 1–4.

## §4 Ambiguity handling

- An unresolved contract is not a finding. It becomes an open question with: owner, artifact needed, decision deadline.
- Arbiter may not assign severity to an open question. Open questions appear in the report under a separate heading so they don't inflate the verdict.
- If an open question blocks a Critical/High finding, the finding is held at its current severity and flagged [BLOCKED].

## §5 Disagreement procedure

1. Critic states finding + cited artifact.
2. Prover either supplies contradicting tier-1/2 evidence or concedes.
3. If evidence conflicts at the same tier, Arbiter applies §3 precedence.
4. If still unresolved, the finding downgrades one severity step and is marked [CONTESTED].
5. [CONTESTED] findings require a validation step before closure; they cannot be waived.

## §6 Closure criteria

A finding closes only when all three hold:

- The remediation is applied (config diff or runtime state shown).
- The validation step is executed and its result recorded.
- A re-audit of that layer and its adjacent contracts returns no recurrence.

Closure is recorded in the Remediation Ledger with the validation artifact reference. Verbal confirmation does not close a finding.

## §7 No-weakening rule

A remediation may not reduce another layer's control unless a compensating control is named and the Arbiter signs off. Example: loosening limit_req to make the fail2ban jail fire is acceptable only if the ban threshold is tightened in the same change.

## §8 Escalation

- Critical blocks any release or change window; owner signs off on the fix.
- High requires either a fix or a documented accepted risk signed by the system owner, with an expiry date.
- Medium/Low enter the backlog; no sign-off required, but they are re-audited next cycle.

## §9 Tie-break order for prioritization

Internet reachability → authentication boundary → data confidentiality → availability → UX/documentation.

## §10 Arbiter neutrality

The Arbiter does not author findings and does not run the audit. The Arbiter only: applies the rubric, resolves precedence, records closures, and enforces §7. If the Arbiter is also the system owner, §8 sign-offs require a second reviewer.
