# C++ port status

**Status: initial native check implementation written; compilation and parity validation remain outstanding.**

The C++17 branch now contains concrete implementations for all six host-check modules, wired through the CLI:

- nginx: TLS protocol/HSTS/redirect checks, FTP routing and alias/root exposure checks, PDF auth, warning-page/error-page, request limiting, and facts for Fail2Ban/filesystem checks.
- vsftpd: anonymous access, TLS policy, chroot, writable chroot, native log contract, and jail log-path matching.
- Fail2Ban: required jail presence, nginx error-log integration, log-level/filter contract, connection-limit observability gap, and retry-window/rate comparison.
- Firewall: UFW activation/default policy, public FTP control port, passive range, iptables Fail2Ban hook/order, nftables fallback evidence, and IPv6 hook evidence.
- Filesystem: web/FTP root overlap, symlink bridges, and configured htpasswd permission checks.
- Observability: logrotate policy/reopen/retention and Fail2Ban alert-path evidence.

Shared check context is passed between nginx, Fail2Ban, vsftpd, firewall, and filesystem checks. The CLI supports `--json` and the baseline exit-3 path.

## Important limits

- This is a first C++ translation, **not yet proven parity** with `scripts/stackalign_audit.py`.
- Nginx location parsing is regex-based and does not fully model nginx inheritance, nested blocks, includes, or directive scope.
- Shell inspection uses the existing `popen` helper; its timeout argument is not enforced. Commands are fixed literals in current checks, but the helper is not a general safe command API.
- The small baseline JSON parser and severity comparison still require dedicated regression tests and hardening.
- C++ findings and output have not been compared against a controlled fixture corpus from the Python auditor.
- CMake build, compiler warnings, runtime tests, and sanitizer checks: **NOT RUN** in this environment.

The Python auditor remains unchanged. Do not claim production readiness or parity until build, test, fixture comparison, and review are complete.
