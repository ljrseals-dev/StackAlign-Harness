# Python/C++ parity runner

The C++ check translation units are currently explicit insufficient-evidence stubs. This runner is therefore scaffolding, not a passing parity suite.

## Python golden capture

Build the Python auditor fixture's command shims in each fixture's `bin/` directory, then run:

```sh
python3 tests/parity/run_parity.py --capture-python-goldens
```

The command shims must be deterministic and must emit checked-in fixture snapshots. The runner prepends that directory to `PATH`, sets `STACKALIGN_FIXTURE_MODE=1` and `STACKALIGN_FIXTURE_ROOT`, and passes fixture paths for web root, FTP root, and vsftpd config.

## Comparison

After building C++:

```sh
cmake -S . -B build
cmake --build build --parallel
python3 tests/parity/run_parity.py
```

The runner compares verdict, finding tuples `(layer, key, severity, type)`, and insufficient-evidence tuples `(layer, missing)`. Display IDs, timestamps, evidence hashes, JSON order, and exit-output prose are intentionally excluded. Exit codes are compared.

Custom runner commands can be supplied as shell-like argv strings or JSON arrays. Supported placeholders are `{repo}`, `{fixture}`, `{out}`, and `{python}`. Both commands must write `{out}/report.json`.

## Fixture contract

Each directory under `fixtures/` has a `case.json` manifest. Optional `sha256` entries pin fixture inputs. A fixture must contain `web-root/`, `ftp-root/`, `vsftpd.conf`, and `bin/` command shims before it can be run against the default CLIs.

No runner may call real host services or modify host firewall/service state. The current Python CLI has no native fixture-root option, so PATH shims are required for its inspection commands. The C++ shell helper currently ignores its timeout and uses a shell; do not run untrusted fixture data through it.

## Status

- Python-only golden capture: implemented, NOT RUN.
- C++ check modules: still stubs; parity comparison is expected to fail until they are implemented.
- Nginx edge corpus: parser torture inputs only; not evidence that the C++ regex parser handles effective nginx semantics.
- No live-host audit, dynamic test, or Layer 8/10 claim is made.
