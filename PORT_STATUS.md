# C++ port status

**Status: foundation only — not auditor parity.**

The Python implementation in `scripts/stackalign_audit.py` remains the canonical
Layers 1–7 auditor. The C++17 target is an experimental foundation for native
report/evidence/baseline primitives and CLI wiring.

- The C++ host-check translation units are not proven equivalent to the Python
  checks.
- The C++ nginx inspection is regex-based and does not fully model nginx block
  inheritance, nested scopes, include ordering, or effective location precedence.
- The C++ shell helper currently does not enforce its timeout argument. Do not
  treat it as a safe general command runner.
- C++ baseline parsing and JSON serialization require dedicated parity and
  adversarial-input tests before operational use.
- A successful CMake build proves compilation only. It does not prove report
  parity, read-only behavior, host safety, or runtime enforcement.
- Layer 8 dynamic tests and Layer 10 authority decisions remain outside the
  static auditor by contract. Layer 9 provenance remains partial.

**Validation record for this branch:** CMake build and Python tests are delegated
to the added GitHub Actions workflow. Until a green run is recorded, results are
**NOT RUN / NOT VERIFIED**. Do not claim C++ parity or production readiness.
