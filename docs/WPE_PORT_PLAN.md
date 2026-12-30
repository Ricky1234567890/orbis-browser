# WPE WebKit port plan

## Upstream facts checked
- OrbisWeb uses WPE WebKit 2.54.2.
- Its build guide uses a PS4 toolchain, dependency builds, Mesa and WPE WebKit build/pack steps.
- Its README reports tests on firmware 14.00 (PS4 Pro) and 13.52 (original PS4); firmware 11.00 is not listed as tested.
- This is not a drop-in library for the previous OpenOrbis UI prototype.

References:
- https://github.com/iHaiDeeZ/OrbisWeb
- https://github.com/iHaiDeeZ/OrbisWeb/blob/main/docs/BUILDING.md

## Minimal first milestone
Do not include extensions, torrent support, archive/file manager, WebGPU, multiple tabs or a large download manager unless required by the upstream runtime. First reproduce the upstream WPE WebKit build and confirm it boots on the target console.

## Gates
1. Linux x86_64 build environment with sufficient disk, RAM and build time. Pin all revisions. Do not provision paid cloud resources without explicit approval.
2. Build and inspect a baseline package, preserving license files and notices.
3. Install and launch on PS4 firmware 11.00. If it fails, capture logs and stop before feature work.
4. Verify HTTPS page loading, layout, form entry, navigation and DualShock 4 input.
5. Test HTML5 video and audio separately, including audible output through TV/headset. Do not claim YouTube or DRM streaming works until tested.

## Decision rule
If the upstream build cannot be reproduced or firmware 11.00 cannot boot the baseline, do not build a second browser engine from scratch. Report the exact blocker and reassess whether to use the upstream release directly.
