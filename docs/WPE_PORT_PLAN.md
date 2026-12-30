# WPE WebKit port plan

## Upstream facts checked

- OrbisWeb v1.10 (published 2026-12-07) is the latest upstream release currently listed.
- Its official package asset is `OrbisWeb-v01.10.pkg`, 660,471,808 bytes.
- Published SHA-256: `43c5e90a4126cc5252e5ac7688aabe5ee9f7a3a64f028f541a49c3e63c029a76`.
- OrbisWeb uses WPE WebKit 2.54.2.
- Its README reports testing on PS4 Pro firmware 14.00 and original PS4 firmware 13.52. Firmware 11.00 is not listed as tested.
- The release notes mention a fix for some PS4 base/Slim consoles where opening the sound port during video playback could cause the app to exit. This makes actual audio testing especially important.

References:
- Source: https://github.com/iHaiDeeZ/OrbisWeb
- Build guide: https://github.com/iHaiDeeZ/OrbisWeb/blob/main/docs/BUILDING.md
- Latest release: https://github.com/iHaiDeeZ/OrbisWeb/releases/tag/v1.10
- Direct package: https://github.com/iHaiDeeZ/OrbisWeb/releases/download/v1.10/OrbisWeb-v01.10.pkg

## Important change to our approach

Do **not** start by compiling the entire engine. First use the official upstream release as a compatibility baseline on the target PS4. That avoids spending time and cloud resources rebuilding a 660 MB packaged browser before we know whether its runtime works on firmware 11.00.

This package is upstream OrbisWeb, not a custom build from this repository. It is a test baseline only; do not label it as our own browser.

## First test: firmware 11.00

1. Download the official v1.10 package from the release link above.
2. Verify its SHA-256 against the published value if a trusted hashing tool is available.
3. Install through GoldHEN Package Installer.
4. Launch and note whether it reaches the browser home page.
5. Test a simple HTTPS page and ordinary navigation.
6. Test a short public HTML5 video and confirm sound through TV/headset.
7. If it exits or freezes, preserve `/data/Wisp/logs/ui.log` and `web.log` before retrying.

Do not change firmware or bypass console security to perform this compatibility test.

## If the official package boots

Then we can decide whether to:
- keep the upstream browser as the working baseline, or
- build a minimal derivative/fork after checking the GPL-2.0-or-later obligations and third-party licenses.

A stripped UI alone will not necessarily make the engine significantly lighter: WebKit, graphics and media dependencies account for much of the runtime.

## If the official package does not boot

Only then consider reproducing the source build. The upstream guide uses WSL Ubuntu, ps4-kit, a PS4 toolchain, 23 dependency builds, Mesa and WPE WebKit 2.54.2 with PS4-specific patches. It is not a small OpenOrbis-only build.

No paid runner or cloud VM may be provisioned without explicit approval.
