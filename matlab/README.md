# MATLAB services — Capsulecraft Fusion

Models for the fusion objectives, written for MATLAB desktop or
**MATLAB Online** (MathWorks cloud service; sign in with your own
MathWorks account — no credentials are stored in this repository):

| Script | Objective |
|---|---|
| `intrinsic_regulators_model.m` | Cube solar/zenith grid, 12-step radius sweep + sensor shadowing, dielectric reference table, eV/calorie conversion, 98.6 °F node-lock, source-byte tones → WAV, PNG figure |
| `oss_node_spine_model.m` | OSS essentials (7 tasks, 4 jobs, 6 commands, 5 tiers), acronym complex, Baphomet-Complex chain, egress/ingress node-spine figure |
| `run_all.m` | Entry point: runs both, saves PNG/WAV outputs |
| `../signal-server-engine/matlab/black_tower_model.m` | Black Tower mirror-tier model |

Run: open MATLAB / MATLAB Online, `cd` to this folder, run `run_all`.

Status honesty: these scripts were authored and syntax-reviewed here;
MATLAB itself is not installed in the build environment, so execution
and PNG/WAV generation are **unverified until run in MATLAB**.
Everything is SIMULATED; no RF/OTA emission;
`external_actions_enabled=false`.
