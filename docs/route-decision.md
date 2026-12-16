# Route Decision: First Execution on a Real PS4

- **Date:** 2026-12-16
- **Console:** original PS4, firmware 9.00, GoldHEN 2.4b18.7
- **Goal:** the first successful execution of LEGO Batman on this console. The first result may be limited.
- **Public-tool goal:** a tool other people can use with their own legitimately purchased copies. The repository stays free of game files.

Labels: **[Reported]** from a project's own page, not run by us. **[Observation]** from the owner's own logs. **[Hypothesis]** my reasoning.

## Decision

| | Route | Why |
|---|---|---|
| **Primary** | **WinePS4 (Wine 11 as a native PS4 app)** as the execution environment | Explicitly targets the base PS4; installs with GoldHEN's Package Installer; runs a Windows `.exe` copied to `/data` and opened from Files; Steam client reported working; per-game DXVK or Wine Direct3D settings; v01.31 released within the last week. [Reported] |
| **Backup** | **OrbisDesk**, already installed | The only environment shown to start Windows programs on this console at firmware 9.00 [Observation]. Its developer is working on the x64 runtime installer problem (owner statement). Not waited for. |

Firmware 9.00 support is **not stated** by WinePS4, PCPS4 or OrbisDesk. The first test finds out.

## The four options compared

| Option | Evidence for | Evidence against | Verdict |
|---|---|---|---|
| WinePS4 | Base PS4 target, easy install, Steam, active releases | About 1 GiB memory per app and no Direct3D 12 in its README (Nov 2026 copy); "much of the release hasn't been tested on console"; firmware unstated; tiny project (8 stars) | **Primary** |
| OrbisDesk | Already on this console | Installer step failed on the x64 runtime; dev fix pending | **Backup** |
| PCPS4 v0.5.1-alpha | 64-bit only, DXVK, Minecraft/SuperTuxKart in dev builds | No in-game audio, no Steam in the package, many black screens, 459 MB package, firmware unstated | Third; test only if both above fail |
| Minimal native PS4 compatibility prototype (ours) | Full control | Duplicates what the Wine projects already do; months of work before the first Windows program runs | Rejected for now |
| Direct Unreal asset inspection | Teaches formats | Executes nothing, needs a legitimately purchased copy, assets are encrypted by default [Hypothesis] | Milestone 3, after execution proof |

## Milestones

| # | Milestone | Success looks like | Needs the game? |
|---|---|---|---|
| 1 | Windows test program runs on the console | `wine-probe.exe` writes `probe-report.txt` | No |
| 2 | Hardware measured | Report shows memory, CPU features (AVX2), D3D12 result; `mem-probe.exe` shows the memory ceiling | No |
| 3 | Investigate the game | Engine version, dependencies, platform requirements, from a **legitimately purchased** copy and public sources | Yes (purchased) |
| 4 | Smallest game execution | The launcher, then the game's start-up, through the real Steam or Epic client | Yes (purchased) |
| 5 | Optimisation | Only after 4 | Yes |

## Honest limits

- Milestones 1 and 2 are realistic within days. Milestone 4 is blocked by two things in the evidence so far: a memory limit far below the game's needs and no Direct3D 12 in WinePS4. Milestone 2 measures exactly those.
- Denuvo has to accept the environment. This project will not bypass it, will not use Steam emulators for this game, and will not analyse, run or modify a copy that was not purchased.
- If milestone 2 shows a ceiling far below what the game needs, the result is recorded as a measured finding, and the project moves to the fallback or to the rights-holder route.
