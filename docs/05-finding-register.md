# Cycle 2 Finding Register — ljrseals-dev StackAlign

Cycle: 2 · Opened: ______ · Register owner: ______ · Arbiter: ______
Prior register: Cycle 1 (F-01 … F-07) — closed items remain in the Ledger, not here.
Purpose: fixed slots for new findings so nothing is appended ad hoc and nothing collides with a Cycle 1 ID.

---

## Part 1 — Intake Rules

A candidate becomes a finding only if all four hold. If any fails, it goes to the appropriate bin instead.

| Rule | Test | Fail → goes to |
|------|------|----------------|
| I1 · Artifact-backed | Cited at evidence tier 1–3 (§1) | Observation log (not a finding) |
| I2 · Control claim | Names a control that is claimed but not enforced, or a contract that is broken | Note (not a finding) |
| I3 · Distinct | Not a duplicate of F-01…F-07 or an earlier Cycle 2 ID | Merge into existing ID, append evidence |
| I4 · Actionable | Has a remediation and a validation step in words | Open question register (if ambiguous, §4) |

Rejected candidates log (kept so the same non-finding isn't re-proposed next cycle):

| Ref | Candidate | Rejected because | Re-proposed? |
|-----|-----------|------------------|--------------|
| R-01 |  |  |  |
| R-02 |  |  |  |

---

## Part 2 — ID Allocation Policy

- New findings take the next free number in sequence: F-08, F-09, F-10 …
- IDs are never reused, even if a finding is closed the same cycle. A closed F-09 leaves a gap, not a freed slot.
- A finding that recurs after closure is a new ID with recurs: F-xx in its field set — do not reopen the old number.
- A finding split into two takes two new IDs and both cite split-from: F-xx.
- A finding merged keeps the lower ID; the absorbed ID's slot is marked MERGED → F-xx.
- Cross-layer risks get X-nn; open questions Q-nn; compensating controls C-nn. Separate sequences, same no-reuse rule.

---

## Part 3 — Deduplication Against Cycle 1

Before allocating a new ID, check the candidate against the Cycle 1 set. Answer per row.

| Cycle 1 ID | Same layer + same control? | Same contract? | Verdict |
|------------|----------------------------|----------------|---------|
| F-01 | vsftpd log format |  | new / duplicate / variant |
| F-02 | limit_req reachability |  |  |
| F-03 | passive range vs firewall |  |  |
| F-04 | ban action ordering |  |  |
| F-05 | HSTS |  |  |
| F-06 | path bridge |  |  |
| F-07 | alerting |  |  |

variant = related but distinct control; gets a new ID and cites variant-of: F-xx.

---

## Part 4 — Blank Finding Slots (F-08 … F-15)

Each slot uses the full field schema below. Leave a field blank only if it genuinely does not apply — and then write n/a with a reason.

Field schema (applies to every slot)

```
ID:              F-__
Layer:           (1–7, or a→b for contract findings)
Contract ref:    (e.g. 4→5, or n/a)
Type:            misalignment | unvalidated_assumption | contract_breach | safety_risk | observability_gap
Severity:        critical | high | medium | low   (§2 rubric — not negotiable)
Evidence tier:   1 | 2 | 3        (§1 — tier 4–6 cannot support a finding)
Artifact ref:    (file path / command label / log line ID)
Finding:         (one sentence: claimed control X is not enforced / contract Y is broken)
Remediation:     (the fix, in words)
Validation:      (how closure is proven, in words — must produce an artifact)
Dependencies:    (IDs that must close first, or "none")
Compensating:    C-__ or none      (§7 — if any, Arbiter sign-off required)
Flags:           [CONTESTED] / [BLOCKED] / [VARIANT-OF F-__] / [RECURS F-__] / none
Owner:           
Status:          Open | Blocked | Contested | Closed
Opened (cycle):  2
```

---

### F-08

```
ID:              F-08
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-09

```
ID:              F-09
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-10

```
ID:              F-10
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-11

```
ID:              F-11
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-12

```
ID:              F-12
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-13

```
ID:              F-13
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-14

```
ID:              F-14
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

### F-15

```
ID:              F-15
Layer:           
Contract ref:    
Type:            
Severity:        
Evidence tier:   
Artifact ref:    
Finding:         
Remediation:     
Validation:      
Dependencies:    
Compensating:    
Flags:           
Owner:           
Status:          Open
Opened (cycle):  2
```

Overflow: if more than eight findings emerge, continue the schema at F-16 onward on a continuation page. Do not compress two findings into one slot.

---

## Part 5 — Cross-Layer Risk slots (X-01 … X-03)

For risks that belong to no single layer — emergent from a pair or from three-layer interaction. These are findings, but they have no owning layer.

```
ID:              X-__
Layers involved: (e.g. 3 + 6, or 4 + 1 + 7)
Type:            contract_breach | safety_risk | observability_gap
Severity:        
Evidence tier:   
Artifact ref:    
Risk:            (the emergent behaviour, one sentence)
Why no layer owns it: 
Remediation:     
Validation:      
Flags:           
Status:          Open
```

| Slot | Filled? |
|------|---------|
| X-01 |  |
| X-02 |  |
| X-03 |  |

---

## Part 6 — Open Question Slots (Q-05 … Q-08)

Cycle 1 carried Q-01 … Q-04. New ambiguities land here, not in the finding table (§4: open questions do not receive severity).

```
ID:              Q-__
Question:        (a yes/no or a specific value)
Why it blocks:   (which finding or contract cannot be resolved without it)
Owner:           
Artifact needed: 
Deadline:        
Status:          Open
```

| Slot | Question | Blocks |
|------|----------|--------|
| Q-05 |  |  |
| Q-06 |  |  |
| Q-07 |  |  |
| Q-08 |  |  |

---

## Part 7 — Compensating Control Slots (C-05 … C-07)

Only needed if a remediation in this cycle removes or weakens a control. §7 applies: name the control removed, name the substitute, get Arbiter sign-off before the change lands.

```
ID:              C-__
Tied to:         F-__ / X-__
Change:          (what is being done)
Control removed: (what gets weaker)
Substitute:      (what compensates)
Arbiter sign-off: (name + date — blank = control not active)
Expiry:          
Status:          Proposed | Active | Retired
```

| Slot | Tied to | Status |
|------|---------|--------|
| C-05 |  |  |
| C-06 |  |  |
| C-07 |  |  |

---

## Part 8 — Register Rollup

| Category | IDs | Count |
|----------|-----|-------|
| Open findings (F-) |  |  |
| Open cross-layer risks (X-) |  |  |
| Blocked |  |  |
| Contested |  |  |
| Closed this cycle |  |  |
| Open questions (Q-) |  |  |
| Active compensating controls (C-) |  |  |

### Severity tally

| Severity | Open at cycle start | New this cycle | Closed this cycle | Open at cycle end |
|----------|---------------------|----------------|-------------------|-------------------|
| Critical | 0 |  |  |  |
| High | 3 (F-01, F-03, F-06) |  |  |  |
| Medium | 4 (F-02, F-04, F-05, F-07) |  |  |  |
| Low | 0 |  |  |  |

### Verdict feed

The register feeds Section F of the Re-Audit Sheet. Copy these three numbers into it:

- Critical open at cycle end: ______
- High open at cycle end: ______
- Active compensating controls: ______

If any of the three is non-zero, the cycle verdict cannot be Aligned.

---

## Part 9 — Register Integrity Checks (run before sign-off)

| Check | Pass condition | Result |
|-------|----------------|--------|
| No duplicate IDs | Every ID appears once across F/X/Q/C |  |
| No reused IDs | No ID below the current high-water mark is new |  |
| Every finding has an artifact | No finding at tier 4–6 |  |
| Every open question has an owner | No blank owner |  |
| Every active compensating control has sign-off | No active C- with blank sign-off |  |
| Every [BLOCKED] cites a question | Each blocked finding names a Q- |  |
| Every closed finding has validation artifact | No closure on assertion alone |  |

A failed integrity check blocks the cycle from closing. Record the failure and the fix:

---

## Part 10 — Sign-Off

| Role | Name | Signature | Date |
|------|------|-----------|------|
| Register owner |  |  |  |
| Arbiter (§10 — must differ from system owner) |  |  |  |
| System owner (required if any High remains open, §8) |  |  |  |

High-water mark at close: F-___ · X-___ · Q-___ · C-___
Carry to Cycle 3: ______
