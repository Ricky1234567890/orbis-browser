# WPE WebKit port plan

## Upstream facts verified

- OrbisWeb identifies WPE WebKit 2.54.2 as its page engine.
- Its published build guide uses a PS4 toolchain, dependency builds, Mesa and a WebKit build/pack step.
- Its README reports test consoles on firmware 14.00 (PS4 Pro) and 13.52 (original PS4). Firmware 11.00 is not listed as tested.
- Its build guide describes a constrained PS4 memory layout and platform-specific WebKit changes. This is not a drop-in library for the old OpenOrbis UI project.

Reference repositories:
- https://github.com/iHaiDeeZ/OrbisWeb
- https://github.com/iHaiDeeZ/OrbisWeb/blob/main/docs/BUILDING.md

## Scope reduction

The first useful browser should avoid optional subsystems. Do not include extensions, torrent support, archive/file manager, WebGPU, multiple tabs or a large download manager in the first milestone unless the upstream runtime requires a component.

The first milestone is not to reimplement WebKit. It is to reproduce a known upstream WPE WebKit build and confirm it can start on the target console.

## Required gates

### Gate A — build environment
- Linux x86_64 environment with sufficient disk, RAM and build time.
- Pin upstream revisions and toolchain versions.
- Keep build output separate from the previous OpenOrbis prototype.
- No paid runner or cloud VM may be provisioned without explicit approval.

### Gate B — package and boot
- Build a baseline package from the upstream source with license files and notices intact.
- Verify package metadata and artifact hash.
- Install and launch on a PS4 running firmware 11.00.
- If launch fails, capture logs and stop before feature work.

### Gate C — browser basics
- Load a simple HTTPS page.
- Verify text, layout, form entry and navigation.
- Verify DualShock 4 input.

### Gate D — media
- Test a public HTML5 video sample and audio sample.
- Confirm sound through the TV/headset.
- Test codec/container support separately; do not claim YouTube or DRM streaming works until tested.

## Decision rule

If the upstream build cannot be reproduced or firmware 11.00 cannot boot the baseline, do not build a second browser engine from scratch. Report the exact blocker and reassess whether to use the upstream release directly.
