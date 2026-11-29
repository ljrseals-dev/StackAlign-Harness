# Minimal host fixture

This fixture exists to exercise deterministic command shims and Python golden capture. It is not a clean/pass host and it is not currently comparable to C++ because all six C++ check translation units still emit placeholder evidence gaps.

The command outputs are synthetic snapshots. They do not prove live UFW, nftables, iptables, nginx, or Fail2Ban behavior.
