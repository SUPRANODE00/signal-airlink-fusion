"""Capsulecraft Fusion structure checks (stdlib only)."""
import json
import os
import unittest

ROOT = os.path.join(os.path.dirname(__file__), "..")


def read(*parts):
    with open(os.path.join(ROOT, *parts), encoding="utf-8") as fh:
        return fh.read()


class FusionTests(unittest.TestCase):
    def test_both_repositories_present(self):
        for path in (
            "signal-server-engine/docs/intrinsic-regulators.html",
            "signal-server-engine/api/intrinsic_regulators.py",
            "live-phone-call-emulator/oss/README.md",
            "live-phone-call-emulator/server.js",
            "index.html", "README.md", "FUSION.md",
        ):
            self.assertTrue(os.path.exists(os.path.join(ROOT, path)), path)

    def test_deleted_portrait_absent(self):
        for dirpath, _dirs, files in os.walk(ROOT):
            self.assertNotIn("jachin-boaz.jpg", files, dirpath)
        self.assertTrue(os.path.exists(os.path.join(
            ROOT, "signal-server-engine/docs/assets/gallery/"
                  "jachin-boaz-pillars.jpg")))

    def test_matlab_services(self):
        model = read("matlab", "intrinsic_regulators_model.m")
        for token in ("98.6", "1.778", "audiowrite", "REG-AGENT-01",
                      "external_actions_enabled=false", "SIMULATED"):
            self.assertIn(token, model, token)
        oss = read("matlab", "oss_node_spine_model.m")
        for token in ("oss emit zenith", "tier-5-zenith",
                      "subzero-backplane", "union-of-opposites"):
            self.assertIn(token, oss, token)
        self.assertIn("MATLAB Online", read("matlab", "README.md"))

    def test_unreal_services(self):
        project = json.loads(read("unreal", "CapsulecraftFusion.uproject"))
        self.assertEqual(project["Modules"][0]["Name"],
                         "CapsulecraftFusion")
        actor = read("unreal", "Source", "CapsulecraftFusion",
                     "ZenithAxisActor.cpp")
        for token in ("SENSOR-ZENITH", "SHADOWED", "1.778",
                      "InitiateRadiusSweep"):
            self.assertIn(token, actor, token)
        oss = read("unreal", "Source", "CapsulecraftFusion",
                   "OSSCommandComponent.cpp")
        self.assertIn("oss atlantis surface", oss)
        self.assertIn("Pixel Streaming", read("unreal", "README.md"))

    def test_trigger_registry_empowered(self):
        registry = json.loads(read(
            "registry", "capsulecraft-node-registry.json"))
        triggers = registry["triggers"]
        for name in ("database_schema_present", "airlink_tables_seeded",
                     "ble_scan_observed", "left_shoulder_loop"):
            self.assertTrue(triggers[name]["enabled"], name)
        self.assertFalse(triggers["external_actions_enabled"]["enabled"])
        self.assertFalse(triggers["rf_emission"]["enabled"])
        self.assertEqual(
            registry["compartments"]["TELEMETRY"]["database"]["tables"],
            49)
        sql = read("sql", "trigger_empower_20261217.sql")
        self.assertIn("capsulecraft_trigger_registry", sql)
        self.assertIn("'external_actions_enabled', 0", sql)
        # No raw MAC addresses anywhere in the registry.
        text = read("registry", "capsulecraft-node-registry.json")
        self.assertNotRegex(text, r"([0-9A-F]{2}:){5}[0-9A-F]{2}")

    def test_honest_labelling(self):
        for path in ("README.md", "FUSION.md", "index.html"):
            text = read(path)
            self.assertIn("external_actions_enabled=false", text, path)


if __name__ == "__main__":
    unittest.main()
