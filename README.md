# ORBIS BROWSER — Native UI starter

Status: **prototype shell only**. This is not yet a functional web browser and does not contain a web-rendering engine.

Target: PS4 homebrew development with the OpenOrbis toolchain. Intended build route: GitHub Actions using the OpenOrbis toolchain action.

## What this starter contains
- SDL2-based native application entry point
- 16:9 dark interface layout prototype
- Basic controller/keyboard navigation between Home, Bookmarks, and History panels
- GitHub Actions workflow to attempt a homebrew build and publish build outputs

## Important limitations
- A real browser needs a compatible HTML/CSS/JavaScript engine and networking integration. Neither is included here.
- A successful CI build only proves that the starter compiles and packages; it does not prove it runs on every console/firmware.
- Firmware 11.00 compatibility must be tested on the user's own supported development setup.
- This project does not include console exploits, security bypasses, or firmware modifications.

## Build
Push the repository to GitHub. The workflow at `.github/workflows/build.yml` runs on push or manual dispatch. It uses OpenOrbis' documented toolchain action and uploads generated `.pkg`/`eboot.bin` files as workflow artifacts.

If the action or package step fails, inspect the Actions log before changing toolchain versions or build flags.

## Controls in the prototype
- D-pad / arrow keys: move between navigation items
- Cross / Enter: select
- Circle / Escape: return to Home
- Options / Backspace: toggle the side panel

## Next milestones
1. Confirm the starter builds.
2. Add readable UI text and settings persistence.
3. Evaluate a browser engine that can legally and technically be ported to this target.
4. Integrate networking and page rendering only after the engine feasibility review.
