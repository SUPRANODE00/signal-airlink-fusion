# Unreal services — Capsulecraft Fusion

Unreal Engine 5 project scaffold implementing the fusion objectives
as a real-time 3D scene: zenith-axis cube with solar/zenith grid,
radius sweep with receptive-sensor shadowing, and the OSS command
model. SIMULATED visualization only — no RF/OTA emission,
`external_actions_enabled=false`.

## Open it (Epic services)

1. Install **Unreal Engine 5.4+** via the Epic Games Launcher
   (your own Epic account; no credentials in this repository).
2. Open `CapsulecraftFusion.uproject`; accept the rebuild prompt
   (C++ module `CapsulecraftFusion`).
3. In the level, place **AZenithAxisActor**; call
   `InitiateRadiusSweep` / `AutoSynchronizeGrid` from Blueprint or
   the Details panel, and read `SweepHits` for beam/shadow results.
4. Add **UOSSCommandComponent** to any actor and call
   `RunOSSCommand("oss status")` etc. from Blueprint/UI.
5. Optional Epic services: **Pixel Streaming** plugin is enabled in
   the `.uproject` for browser streaming from your own host;
   **MetaHuman** / **Quixel Megascans** can supply avatar/environment
   assets under your Epic account. None are required for the model.

## Source

| File | Objective |
|---|---|
| `Source/CapsulecraftFusion/ZenithAxisActor.*` | Cube, zenith axis (+Z 1.778 m), sweep beam, 6 receptive sensors, shadowing |
| `Source/CapsulecraftFusion/OSSCommandComponent.*` | OSS 6-command deterministic model, 5 reservation tiers |
| `Config/DefaultEngine.ini` | Startup map + simulated-mode console variables |

Status honesty: authored and reviewed here; Unreal Editor is not
installed in the build environment, so compile/run in-engine is
**unverified until opened in Unreal Engine 5**.
