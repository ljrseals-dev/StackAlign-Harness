import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INVENTORY = ROOT / "parity" / "cpp_stub_inventory.json"


class TestCppStubInventory(unittest.TestCase):
    def test_every_host_check_is_explicitly_blocked(self):
        data = json.loads(INVENTORY.read_text(encoding="utf-8"))
        self.assertEqual(data["status"], "NOT_IMPLEMENTED")
        self.assertTrue(data["promotion_blocker"])
        self.assertEqual(len(data["modules"]), 6)
        for module in data["modules"]:
            with self.subTest(module=module["file"]):
                self.assertEqual(module["status"], "stub")
                self.assertTrue((ROOT.parent / module["file"]).is_file())
                source = (ROOT.parent / module["file"]).read_text(encoding="utf-8")
                self.assertIn("r.need(", source)


if __name__ == "__main__":
    unittest.main(verbosity=2)
