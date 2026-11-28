# C++ port status

This branch establishes the native C++17 build structure and shared report/evidence/baseline primitives.

**Status: FOUNDATION ONLY — NOT AUDITOR PARITY.**

- Existing Python auditor is untouched.
- Evidence collection, report structures, manifest serialization, baseline finding comparison, and CLI scaffold are being ported.
- Host inspection/check modules currently emit explicit `INSUFFICIENT_EVIDENCE` notices rather than claiming Python parity.
- No C++ build or tests have been run in this environment.
- Each check translation unit must be implemented and validated against the exact Python auditor revision before parity can be claimed.
