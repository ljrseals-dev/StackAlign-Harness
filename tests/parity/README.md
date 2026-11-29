# Python/C++ parity runner

The six C++ check translation units are currently explicit insufficient-evidence stubs. This runner is scaffolding, not a passing parity suite.

## Python golden capture

Run:

```sh
python3 tests/parity/run_parity.py --capture-python-goldens
```

The fixture manifest provides canned output for command shims and a `rootfs/` snapshot for fixed `/etc` and `/var` file reads. The runner sets `STACKALIGN_FIXTURE_ROOTFS`; the Python auditor redirects only those system paths into that tree. Missing fixture files remain missing and never fall back to the host. The runner creates temporary executable shims in each backend's output directory, prepends them to `PATH`, and sets `STACKALIGN_FIXTURE_MODE=1` and `STACKALIGN_FIXTURE_ROOT`. It passes fixture paths for the web root, FTP root, and vsftpd config.

**Isolation limitation:** the current Python auditor also reads fixed `/etc` paths (UFW defaults, logrotate policies, and Fail2Ban config). Command shims alone do not isolate those reads. Therefore current golden capture is useful for plumbing and initial characterization, but must not be treated as a hermetic or cross-run stable oracle until a fixture-filesystem adapter is added.

## Comparison

After building C++:

```sh
cmake -S . -B build
cmake --build build --parallel
python3 tests/parity/run_parity.py
```

The runner compares verdict, finding tuples `(layer, key, severity, type)`, evidence-gap tuples `(layer, missing)`, and exit code. Display IDs, timestamps, evidence hashes, JSON order, and exit-output prose are intentionally excluded. Duplicate finding/gap identities and malformed reports fail closed.

Custom runner commands can be supplied as shell-like argv strings or JSON arrays. Supported placeholders are `{repo}`, `{fixture}`, `{out}`, and `{python}`. Both commands must write `{out}/report.json`.

## Fixture contract

Each runnable directory under `fixtures/` has a `case.json` manifest. Optional `sha256` entries pin fixture inputs. The default CLI expects `web-root/`, `ftp-root/`, and `vsftpd.conf`; command snapshots are stored under `commands` in the manifest and exposed through temporary shims.

The `nginx-edge-cases/` directory is a parser corpus, not a runnable host fixture. It contains eight adversarial syntax/semantics inputs. A future parser test must assert syntax rejection and effective configuration semantics, not merely regex matches.

No runner may modify host firewall/service state. The C++ shell helper currently ignores its timeout and uses a shell; do not pass untrusted fixture content through it.

## Status

- Runner and report normalizer: written; CI test status pending for this revision.\n- Fixed `/etc` and `/var` file reads: fixture-root adapter written and unit-tested in the Python contract suite; no host fallback when enabled.
- Python-only golden capture: implemented, NOT RUN.
- C++ check modules: all six remain stubs; parity comparison is expected to fail.
- Nginx edge corpus: written; not yet consumed by a parser test.
- No live-host audit, dynamic test, or Layer 8/10 claim is made.
