# ORBIS BROWSER — WPE WebKit rebuild

This branch replaces the earlier native UI-only prototype with a new browser-engine direction based on **WPE WebKit**.

## Target

- PS4 jailbreak / GoldHEN
- Firmware target: 11.00 (not yet verified)
- One browser tab initially
- Open user-entered websites
- HTML, CSS and JavaScript through WPE WebKit
- HTML5 video and audio, with audible output
- DualShock 4 navigation
- Minimal UI; no downloads manager, extensions, torrent client or file manager in the first milestone

## Important status

**No working WebKit build or PKG exists in this repository yet.** The previous OpenOrbis UI prototype and its build workflow have been removed from this branch. This is now a clean rebuild track, not a ready-to-install browser.

The main technical reference is [OrbisWeb](https://github.com/iHaiDeeZ/OrbisWeb), which uses WPE WebKit 2.54.2 on PS4. Its upstream README reports testing on firmware 14.00 (PS4 Pro) and 13.52 (original PS4), not 11.00. Compatibility with firmware 11.00 must be tested.

## Build reality

OrbisWeb's published build guide uses a PS4 toolchain plus a large dependency stack, Mesa and WPE WebKit. It is not a small OpenOrbis-only GitHub Actions build. We must first establish a suitable Linux build environment and reproduce a minimal upstream build before writing a new PS4 app shell.

## Milestones

1. Verify upstream source, license obligations and pinned revisions.
2. Reproduce the upstream build in an adequately sized Linux environment.
3. Produce and inspect a baseline package without changing upstream internals.
4. Test installation and startup on PS4 firmware 11.00.
5. Only then trim features and implement the minimal one-tab interface.
6. Test HTTPS navigation, HTML5 video and audible audio on the actual console.

## License

This repository does not copy OrbisWeb source at this stage. Any future reuse or port must preserve the upstream GPL-2.0-or-later obligations and all third-party notices and licenses.
