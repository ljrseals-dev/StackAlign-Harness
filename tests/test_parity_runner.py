#!/usr/bin/env python3
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "parity"))
from run_parity import discover_fixtures, normalize


class TestParityNormalization(unittest.TestCase):
    def test_normalizes_order_and_ignores_display_ids(self):
        first = {
            "verdict": "Conditionally Aligned",
            "findings": [
                {"id": "F-02", "layer": "vsftpd", "key": "ssl_enable",
                 "severity": "high", "type": "misalignment"},
                {"id": "F-01", "layer": "nginx", "key": "tls",
                 "severity": "medium", "type": "misalignment"},
            ],
            "insufficient_evidence": [{"layer": "firewall", "missing": "rules", "inspect": "ufw"}],
        }
        second = {
            "verdict": "Conditionally Aligned",
            "findings": [
                {"id": "X-9", "layer": "nginx", "key": "tls",
                 "severity": "MEDIUM", "type": "misalignment"},
                {"id": "X-8", "layer": "vsftpd", "key": "ssl_enable",
                 "severity": "HIGH", "type": "misalignment"},
            ],
            "insufficient_evidence": [{"layer": "firewall", "missing": "rules", "inspect": "other"}],
        }
        self.assertEqual(normalize(first), normalize(second))

    def test_duplicate_finding_identity_is_rejected(self):
        report = {
            "verdict": "Conditionally Aligned",
            "findings": [
                {"layer": "nginx", "key": "tls", "severity": "high", "type": "x"},
                {"layer": "nginx", "key": "tls", "severity": "medium", "type": "y"},
            ],
            "insufficient_evidence": [],
        }
        with self.assertRaisesRegex(ValueError, "duplicate finding identity"):
            normalize(report)

    def test_missing_evidence_is_not_dropped(self):
        report = {
            "verdict": "Conditionally Aligned",
            "findings": [],
            "insufficient_evidence": [{"layer": "filesystem", "missing": "symlink inventory"}],
        }
        self.assertEqual(
            normalize(report)["insufficient_evidence"],
            [{"layer": "filesystem", "missing": "symlink inventory"}],
        )

    def test_edge_case_corpus_is_not_a_runnable_host_fixture(self):
        names = [p.name for p in discover_fixtures([])]
        self.assertIn("minimal-host", names)
        self.assertNotIn("nginx-edge-cases", names)


if __name__ == "__main__":
    unittest.main(verbosity=2)
