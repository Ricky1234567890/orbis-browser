# ORBIS BROWSER — WPE WebKit rebuild

This repository is moving from the earlier native UI-only prototype to a browser based on **WPE WebKit**.

## Target

- PS4 jailbreak / GoldHEN
- Firmware target: 11.00 (not yet verified)
- One browser tab initially
- Open user-entered websites
- HTML, CSS and JavaScript through WPE WebKit
- HTML5 video and audio, with audible output
- DualShock 4 navigation
- Minimal UI; no extensions, torrents, file manager or multi-tab support in the first milestone

## Status

**There is no working WebKit build or installable PKG in this repository yet.** The previous native UI prototype and its OpenOrbis build workflow have been retired from the active branch.

The technical reference is [OrbisWeb](https://github.com/iHaiDeeZ/OrbisWeb), which uses WPE WebKit 2.54.2 on PS4. Its upstream README reports testing on a PS4 Pro firmware 14.00 and an original PS4 firmware 13.52. Firmware 11.00 is not listed as tested, so compatibility must be verified on the target console.

## First compatibility test

Before attempting a large source build, test the official upstream [OrbisWeb v1.10 release](https://github.com/iHaiDeeZ/OrbisWeb/releases/tag/v1.10) on firmware 11.00. The published package is 660,471,808 bytes; its SHA-256 is documented in [docs/WPE_PORT_PLAN.md](docs/WPE_PORT_PLAN.md).

This is an upstream package used only as a compatibility baseline, not a custom build from this repository. Upstream reports testing on firmware 14.00 (PS4 Pro) and 13.52 (original PS4), not 11.00.

## Build reality

If the official package fails on firmware 11.00, the published build guide requires WSL Ubuntu, ps4-kit, a PS4 toolchain, 23 dependency builds, Mesa and WPE WebKit. This is not a small OpenOrbis-only GitHub Actions build. No paid cloud runner or VM will be provisioned without explicit approval.

## Milestones

1. Verify upstream source, pinned revisions and license obligations.
2. Reproduce the upstream build in an adequately sized Linux environment.
3. Produce and inspect a baseline package.
4. Test installation and startup on PS4 firmware 11.00.
5. Implement the minimal one-tab interface only after the baseline boots.
6. Test HTTPS navigation, HTML5 video and audible audio on the actual console.

## License

No OrbisWeb source is copied into this repository at this stage. Any future reuse or port must preserve the upstream GPL-2.0-or-later obligations and all third-party notices and licenses.
