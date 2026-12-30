# OrbisFox cloud-build feasibility

This note records the cloud-build decision for the OrbisFox engine evaluation. It does not change the existing OpenOrbis build workflow and does not start a paid runner.

## Upstream build requirements

The OrbisFox contributor guide requires a Linux host, at least 100 GB of disk, substantial RAM, and a long native Gecko build. It recommends four build jobs and uses pinned dependencies. The native SDK lane must be selected explicitly with `--sdk homebrew`; its SDK/runtime and generated object tree must not be mixed with the legacy OpenOrbis lane.

## GitHub Actions runner comparison

Current GitHub documentation lists standard `ubuntu-latest` runners with 14 GB SSD and 16 GB RAM for public repositories; private repositories receive 14 GB SSD and 8 GB RAM on the standard Linux runner. These are below the upstream 100 GB disk requirement.

GitHub larger-runner documentation lists:
- 4 vCPU / 16 GB RAM / 150 GB SSD
- 8 vCPU / 32 GB RAM / 300 GB SSD
- Larger sizes beyond that.

A 4-vCPU/16-GB runner only clears the stated disk minimum and may be tight on memory. An 8-vCPU/32-GB/300-GB Linux runner is the more credible cloud target for the first full build, but it is a larger-runner configuration and may require an eligible GitHub plan/billing setup. No such runner has been provisioned or authorized here.

## Decision

Do not add a workflow that runs the full engine on `ubuntu-latest`: it is predictably undersized and would waste a workflow run. Do not switch the existing ORBIS BROWSER workflow to the OrbisFox SDK.

The existing project can still use standard GitHub Actions for lightweight source checks and documentation validation. The full engine build should be a separate workflow with a deliberately selected large Linux runner only after that runner is available and its cost is accepted. If no larger runner is available, use a separately provisioned Linux cloud VM with at least 100 GB disk and adequate RAM, then retain build reports and hashes.

## Next execution gates

1. Confirm availability and acceptable cost of a Linux runner with at least 100 GB free disk; 32 GB RAM is preferred.
2. Run the upstream pinned build exactly as documented, with a fresh isolated worktree and `--sdk homebrew --portable-baseline --jobs 4`.
3. Package with the upstream packaging script and verify the package.
4. Retain the ELF, PKG, build report, package verification report, source revision and SHA-256 values as artifacts.
5. Only then ask for a console-side test on PS4 firmware 11.00. Do not auto-deploy, install or launch anything.

## Evidence distinction

A successful source build, package verification, and a successful PS4 launch are three different evidence levels. None alone proves that all websites, remote video, audio output, or streaming services work. Media validation must test local playback, remote progressive playback, and live/MediaSource playback separately.
