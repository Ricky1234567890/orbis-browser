# Browser engine feasibility: OrbisFox

Status: feasibility review only. This branch does not change the working native UI or claim that web browsing/media playback is implemented.

## User requirements

- Open user-entered HTTP/HTTPS website addresses.
- Render ordinary modern HTML/CSS pages and execute the JavaScript required by those pages.
- Play compatible HTML5 video and audio with sound through the PS4 audio output.
- Keep the browser simple and resource-conscious: one active tab initially, minimal chrome, DualShock 4 navigation.
- Target console: PS4 firmware 11.00.

## Current ORBIS BROWSER baseline

The current application is a native OpenOrbis UI shell. It draws the home screen and on-screen keyboard, accepts an address, and displays an honest "WEB ENGINE NOT CONNECTED" status. It has no web renderer, network stack integration, media pipeline, or audio playback path. A successful current GitHub Actions build only validates this shell.

## OrbisFox findings

OrbisFox is a native Gecko-based browser with HTML/CSS layout, SpiderMonkey JavaScript, NSS networking, software rendering, and software audio/video decoding. It is a much closer functional starting point than writing a browser engine from scratch.

Important limitations documented by the upstream project:
- It is experimental, not production-ready.
- Native JIT is unavailable; JavaScript uses an interpreter fallback.
- Page rendering and media decoding are software-based; no accelerated WebGL/WebGPU page rendering or hardware video decoder.
- Live-stream compatibility is incomplete; YouTube/Twitch live playback and some streaming/network paths are reported broken. Local media playback evidence does not prove remote streaming compatibility.
- Heavy pages can stall the main thread.
- Support is not established across every PS4 model and firmware. Firmware 11.00 must be tested; do not assume compatibility.
- The full engine build expects at least 100 GB disk, substantial RAM, and a lengthy Linux build. The existing GitHub Actions workflow is a small OpenOrbis build and is not a drop-in builder for OrbisFox.

## SDK and integration boundary

The current ORBIS BROWSER shell uses OpenOrbis. Current OrbisFox main documents a separate ps4-homebrew-dev SDK baseline, distinct C++/Rust runtimes, and an explicit homebrew SDK build lane. These SDKs and generated object trees are not interchangeable.

Do not:
- link OrbisFox objects into the existing OpenOrbis binary;
- copy only a prebuilt ELF/PKG and call it an integration;
- switch SDKs inside an existing engine build tree;
- claim video/audio or firmware compatibility without console evidence;
- remove upstream license notices or assume the whole dependency tree is MIT.

OrbisFox's license documentation says original project code is MIT with exceptions; Gecko, FFmpeg, LLVM, fonts, and other components retain their own terms. Any redistribution must preserve the applicable notices and source/relink obligations.

## Proposed implementation path

1. Preserve the current `main` branch as the known-good UI prototype.
2. Build and verify OrbisFox separately using its documented homebrew SDK lane, without modifying the upstream repository.
3. Check whether its current native package launches on the user's PS4 firmware 11.00. Record exact console model, firmware, environment, package version, and test results.
4. Verify a small HTTP page and a valid HTTPS page before testing larger websites.
5. Verify local HTML5 video and audio output first, then remote progressive MP4/WebM playback, then MediaSource/live streaming separately. Record codec/container and audio results; never infer one from another.
6. Only after those checks, choose an integration method: retain OrbisFox as the engine/app and adapt the ORBIS BROWSER identity/UI where its architecture permits, or port the UI into a dedicated OrbisFox application layer. Keep the SDK/runtime boundary intact.
7. Optimize based on measurements: one active tab, conservative cache limits, avoid unnecessary background work, and prefer software decode only where the tested performance is acceptable.

## Acceptance checklist

- [ ] App launches on PS4 firmware 11.00.
- [ ] Address input can open an ordinary HTTP page.
- [ ] HTTPS certificate and hostname validation work normally.
- [ ] HTML/CSS layout and page JavaScript work on representative sites.
- [ ] Compatible local HTML5 video plays.
- [ ] Video audio is audible through TV/headset and pause/seek/volume controls work.
- [ ] Compatible remote progressive video plays with audio.
- [ ] Memory and responsiveness remain acceptable during a sustained playback test.
- [ ] Failure cases are reported honestly; DRM and unsupported live-stream sites are not promised.

## Current decision

OrbisFox is the preferred engine candidate for the first feasibility test because it already contains a native Gecko/media stack. This is not yet a decision to merge its full source into this repository. The next meaningful milestone is a separately verified OrbisFox build and firmware-11.00 console test, not another UI-only build.
