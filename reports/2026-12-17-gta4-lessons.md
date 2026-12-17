# What the GTA IV Work Shows for LEGO Batman on PS4

> **Reference only.** GTA IV is a separate project (Project B) with its own repository. This page records knowledge borrowed from it. No GTA IV code or files are used here.

- **Date:** 2026-12-17
- **Sources read:** the READMEs and documents of `plastikman/gta4-ps4` (archived 2026-12-02), the OrbisDesk `docs/` folder (clone dated 2026-12-17), and the related-work notes in mw3-recomp. I **ran nothing**.
- **Console of record:** original PS4, firmware 9.00, GoldHEN 2.4b18.7.

Labels: **[Reported]** stated by the project, not run by us. **[Hypothesis]** my reasoning. **[Unknown]** not stated.

## 1. Two different things were done with GTA IV

| | A. Recompiled native port | B. The Windows game through Wine |
|---|---|---|
| Project | `gta4-ps4` on Liberty Recompiled (and a PS5 version) | OrbisDesk |
| Starting point | The **Xbox 360** executable (PowerPC), converted ahead of time to native code | The **Windows PC** version, unchanged |
| Needs | The user's own Xbox 360 game files | The user's own PC game |
| Tested on | One PS4 **Pro**, firmware 9.60, boost mode | A PS4 **Pro**, firmware **12.50** (OrbisDesk docs) |
| Result | About 20 to 25 FPS driving, 17 to 20 in busy streets, ~30 FPS in cutscenes. **Not tested on a base PS4.** [Reported] | The gta4-ps4 README says the goal "of running GTA IV at 30+ FPS on PS4 has been achieved using OrbisDesk". OrbisDesk's own notes also record GTA IV loading loops and file-handle errors on earlier builds. [Reported] |
| Applies to LEGO Batman? | **No.** There is no Xbox 360 version, so there is nothing to recompile. | **Yes, as the model for our route**, with a very large size gap (below). |

## 2. Hard numbers worth keeping

From `gta4-ps4` (Pro at about 2.13 GHz, a 2008 game): [Reported]
- About 1,000 to 1,350 draw calls per frame.
- Vulkan command recording cost about 25 to 30 microseconds per draw, plus about 10 microseconds to hand each draw over. That is roughly 35 to 41 ms of one core per frame, which already exceeds a 30 FPS budget of 33 ms.
- Two threads were each near the limit of a Jaguar core. Dropping to 720p gave no gain: the game is CPU bound.
- Its own comparison: the PS5 port of the same code holds about 60 FPS on a CPU core roughly three times faster.

From OrbisDesk (`docs/INPROC_SYNC.md`): [Reported]
- Each Windows wait or signal that went through Wine's server cost 30 to 40 microseconds on the console (62 to 78 microseconds for a wait), and about 120 microseconds in GTA IV. Heavily threaded programs suffer most, which Unreal Engine is.
- A file-handle limit (`EMFILE`) was hit at about 658 open handles in GTA IV's streaming.

## 3. What this means for us

1. **The recompilation technique does not carry over.** It moves a small old console game onto the PS4. LEGO Batman is a 2026 UE5 game for PC, PS5 and Xbox Series.
2. **The Wine route is real**: a 2008, 32-bit, Direct3D 9 game running through Wine and DXVK on PS4 hardware is the closest proof of our route. It is still a very small program compared with LEGO Batman (64-bit, Unreal Engine 5, Direct3D 12 probable, 16 GB RAM minimum).
3. **The CPU budget is the next hard limit after memory.** If a 2008 game with about 1,000 draws already fills a Pro core, a UE5 frame with a larger draw count on a 1.6 GHz base PS4 core is far beyond it. The LEGO Batman draw count is unmeasured. [Unknown] The base PS4's CPU clock is about 25 percent lower than the Pro's. [Hypothesis, from the 1.6 vs 2.13 GHz figures]
4. **Nobody has shown any of this on a base PS4 at firmware 9.00.** Every GTA IV result is from a Pro. Our probes will be among the first measurements for the original model.
5. **A caution about OrbisDesk's own testing notes:** they mention a Steam emulator loader used for GTA IV. This project does not use Steam emulators or any DRM workaround for LEGO Batman.

## 4. Changes to the plan

- The OrbisDesk backup route is stronger than I had it: it is the one with a documented successful run of a Steam PC game on a PS4 (Pro, 12.50). It still needs the x64 runtime fix and a check that it supports firmware 9.00 and the base model.
- New immediate test, with nothing to install: `wine-probe.exe` is freestanding (it imports only `kernel32.dll`), so it does not need the Visual C++ runtime that is blocking OrbisDesk. It can be run on the OrbisDesk you already have, today, and again later on WinePS4. Two environments, same numbers, which is the comparison we need.
- New question for the OrbisDesk developer: whether firmware 9.00 and the original PS4 are supported (draft in the chat).

## Sources

- gta4-ps4: https://github.com/plastikman/gta4-ps4
- Liberty Recompiled: https://github.com/OZORDI/LibertyRecomp
- OrbisDesk: https://github.com/jl-casella/OrbisDesk
- Press coverage of the PS5 port: https://games.gg/news/grand-theft-auto-iv-ps5-recomp-xbox-360-disc/
