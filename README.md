# CAPSULECRAFT FUSION — Signal Server Engine × AIRLINK

**Erik Ivan Rivera, DBA D3M13N 𖤐 CAPSULECRAFT**

A fusion repository joining two Capsulecraft systems into one
node-spine, with fresh history (no file deleted from either source
repository is carried into this history):

- **`signal-server-engine/`** — ZENITH-01 / SOLAR-02 dual-node
  call-state telemetry, Black Tower dialect compiler, Front Face light
  circuitry, gallery, governance, and the Intrinsic Regulators
  essential mapping (dielectrics, IoT, telemetry, simulated
  radiograph, zenith axis, 98.6 °F node-lock, speaker/WAV binary
  conversion, consent-gated microphone/camera).
- **`live-phone-call-emulator/`** — AIRLINK tele-address registry,
  dual daemons, cubicle-origin architecture, hardware spectrum,
  connectivity registry, address scheme + file data tree, IONOS
  deployment scheme, and the **OSS essentials** tree (Operable
  Synthesis Server: tasks, jobs, commands, variables, subzero
  backplane, inverted crux).

## Fusion registry

Registry-agent **REG-AGENT-01** is assigned across both systems:
every receptive sensor in the intrinsic-regulators mapping and every
OSS essential task/job/command resolves to the same ZENITH-01
(TEL-001, zenith figure) / SOLAR-02 (TEL-002, solar figure) node
identities. See `FUSION.md` for the cross-system map.

## Honest labelling

Everything here is a **symbolic / simulation model** unless a page
says otherwise with a verified live endpoint. No real RF or OTA
emission, no real calls, no carrier verification of simulated events,
no medical radiography, no organism creation.
`external_actions_enabled=false` throughout. Microphone and camera
start only on explicit in-tab consent, stay local, and are never
recorded or transmitted. Speaker externalization is ordinary audible
audio on explicit click.

## MATLAB + Unreal services

- **`matlab/`** — MATLAB desktop / MATLAB Online models:
  intrinsic-regulators cube sweep + eV/calorie/node-lock + WAV
  rendering, OSS node-spine figure, `run_all` entry point.
- **`unreal/`** — Unreal Engine 5 project: `AZenithAxisActor`
  (cube, zenith axis, radius sweep, sensor shadowing) and
  `UOSSCommandComponent` (OSS command model), Pixel Streaming
  plugin enabled for optional browser streaming.

Both were authored here and are unverified until run in MATLAB /
Unreal Editor respectively (neither is installed in the build
environment); see each folder's README.

## Run

```bash
# Signal dashboard + pages (static)
python3 -m http.server 8000        # then open / and follow the links

# Signal tests
cd signal-server-engine && python3 -m unittest discover -s tests -v

# AIRLINK tests
cd live-phone-call-emulator && npm test
```

Source repositories (kept intact):
[SUPRANODE00/signal-server-engine](https://github.com/SUPRANODE00/signal-server-engine) ·
[SUPRANODE00/live-phone-call-emulator](https://github.com/SUPRANODE00/live-phone-call-emulator)
