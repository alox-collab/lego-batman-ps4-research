# LEGO Batman: Legacy of the Dark Knight — PS4 Research

> An independent, community research project. **Question:** can *LEGO Batman: Legacy of the Dark Knight* be made to run on an original PlayStation 4?
> **Honest status:** early research. No port exists and no compatibility result is claimed.

![Status](https://img.shields.io/badge/status-early%20research-orange)
![Target](https://img.shields.io/badge/target-PS4%20(original)%20FW%209.00-blue)
![Claims](https://img.shields.io/badge/port%20claimed-no-red)

**Jump to:** [At a glance](#at-a-glance) · [Progress](#progress) · [Goal](#goal) · [Where we are](#where-we-are) · [Roadmap](#roadmap) · [Documents](#documents) · [Help](#how-to-help) · [Notice](#important-notice)

---

## At a glance

| | |
|---|---|
| **What this is** | A documented investigation: what the game needs, what a PS4 can do, and what would have to be true for a port. |
| **What this is not** | An official port, a release, or a way to play the game on PS4 today. |
| **Target console** | Original ("FAT") PS4, firmware 9.00, GoldHEN 2.4b18.7 |
| **Game engine** | Unreal Engine 5 (confirmed by the developer's interview) |
| **Main obstacles found so far** | Memory (reviewers report more than 10 GB of video memory used even at low settings, the PS4 has 8 GB in total), Denuvo copy protection on the PC build, and no source-code access |
| **Method** | Every finding is labelled: **confirmed**, **reported**, **observation** or **hypothesis** |

## Progress

**Last updated:** 2026-12-16 · **Stage:** feasibility research (nothing runs on PS4 yet)

| | Step | Result |
|---|---|---|
| ✅ | Repository, research rules and evidence labels | Done |
| ✅ | Engine and public requirements | Unreal Engine 5 confirmed; PC minimum 16 GB RAM; Denuvo on the PC build |
| ✅ | Read-only review of the PC launcher file | Done ([report](reports/2026-12-15-exe-header-review.md)) |
| ✅ | OrbisDesk test on the console | Closed as the main approach; cause of the failure found ([note](reports/2026-12-15-feasibility-note.md)) |
| ✅ | Direction study and success estimates | Done ([strategy](docs/strategy-ps4-directions.md), [estimates](docs/roadmap-probabilities-and-tasks.md)) |
| ✅ | Console specification | Original PS4, firmware 9.00, GoldHEN 2.4b18.7 |
| ✅ | Wine-on-PS4 feasibility report | Done ([report](reports/2026-12-16-wine-on-ps4-feasibility.md)) |
| ✅ | Route decision | Primary: WinePS4. Backup: OrbisDesk ([decision](docs/route-decision.md)) |
| ✅ | Steam Deck evidence: the game runs through Proton at Low settings, about 30 FPS | Done ([report](reports/2026-12-17-steam-deck-proton-evidence.md)) |
| ✅ | GTA IV lessons: what applies to us and what does not | Done ([report](reports/2026-12-17-gta4-lessons.md)) |
| ✅ | Execution plan and clean-install guide | Done ([plan](docs/execution-plan.md), [install and recovery](docs/clean-install-and-recovery.md)) |
| 🔄 | **W1: probe programs run on the console** | **Next.** Install WinePS4, then run `wine-probe.exe`. Measures usable memory, CPU features and Direct3D 12 availability |
| ⏳ | Contact the rights holders | Not started |
| ⏸ | ps4-kit build workflow | Paused by decision; kept as fallback |
| ⛔ | The real game running on PS4 | **Not achieved. No claim is made.** |

**Findings so far (each is sourced in the documents):**
- The game's published needs are far above a PS4: reviewers report over 10 GB of video memory even at low settings; the PS4 has 8 GB in total.
- Wine-on-PS4 projects exist and run on PS4 hardware, but only small or old games are listed. One reports about 1 GiB of memory per app and no Direct3D 12.
- The PC build is protected by Denuvo. This project will not bypass it, so a retail build can run on PS4 only if the rights holder provides one.

## Goal

**Primary objective:** run the actual LEGO Batman: Legacy of the Dark Knight on a PS4 — not a different game inspired by it.

**Fallback only:** a new, original LEGO-style game built on community PS4 tools, used as a learning vehicle if the primary objective proves blocked.

The project works only with legitimately obtained files, does not bypass copy protection, and plans to contact the rights holders (TT Games, Warner Bros. Games) for permission and cooperation.

## Where we are

| Area | Status |
|---|---|
| Phase | Initial research and direction study |
| Source code | No access (not available to us) |
| OrbisDesk (Wine-based environment) | Evaluated and **closed** as the primary approach |
| Direction study (native port, alternative runtime, independent implementation) | Done — see the strategy document |
| Success estimates | Done — realistic, low for the real game |
| **Milestone W1** (probe programs in a Wine-on-PS4 environment on the console) | **Pending** |

### Development Direction Update

OrbisDesk was evaluated as an initial execution environment. Due to compatibility and practical limitations, it is no longer considered the primary development approach.

The project is now investigating alternative paths toward a native PS4 port, with particular focus on execution compatibility, engine architecture, and platform-specific development.

The original objective remains unchanged: exploring the technical possibility of running LEGO Batman: Legacy of the Dark Knight on PS4.

## Roadmap

Each step has a measurable result. A failed step is recorded as a result, not hidden.

| Step | What | Evidence |
|---|---|---|
| **M0** | Console facts recorded | Done (owner statement) |
| **W1** | Probe programs run in a Wine-on-PS4 environment: memory ceiling, CPU features, Direct3D 12 | Two report files |
| ~~M1, M2~~ | Community PS4 test packages (paused, kept as fallback) | Log file and video |
| **G4** | A Windows test program of ours runs on PS4 through a small compatibility layer | Program output |
| **G6b** | A small Unreal Engine 5 project we package ourselves runs on PS4 | Video, log |
| **Contact** | Ask the rights holders about a build without copy protection, and about permission | Written reply |

The honest view in one line: the real game on this console is a very low probability, and only the rights holders could change that. Details and numbers are in the documents below.

## Documents

| Read this | If you want |
|---|---|
| [Wine-on-PS4 feasibility report](reports/2026-12-16-wine-on-ps4-feasibility.md) | The newest evidence: PCPS4, WinePS4, OrbisDesk, and the three paths compared |
| [Primary research plan](docs/original-game-research-plan.md) | How the original-game objective is approached, step by step |
| [Evidence and authorization](docs/feasibility-evidence-and-authorization.md) | What public sources show, what would count as proof, when to buy the game and contact the rights holders |
| [Roadmap, estimates and tasks](docs/roadmap-probabilities-and-tasks.md) | Success estimates, open-source survey, the owner's task list |
| [Strategy: directions](docs/strategy-ps4-directions.md) | Native port vs alternative runtime vs independent implementation |
| [Prototype roadmap](docs/prototype-roadmap.md) | The prototype tracks |
| [Reports](reports/) | Observations: OrbisDesk test, executable header review, official requirements |
| [Project status](PROJECT_STATUS.md) · [Research plan](RESEARCH_PLAN.md) · [Changelog](CHANGELOG.md) | Where things stand and what changed |

## Repository structure

- `docs/` — research documents and plans
- `reports/` — dated reports and observations
- `assets/` — original diagrams and permitted images
- `tools/wine-probe/` — our own small test programs (source only)
- `CONTRIBUTING.md` — how to contribute

## How to help

- **Technical research:** review the documents and point out mistakes. Cite a source for every claim.
- **Measurements:** if you own the game on a capable PC, public measurements of memory and graphics use are valuable.
- **PS4 homebrew experience:** advice on testing safely on firmware 9.00.
- **Please do not** post game files, keys, cracks or requests to bypass protection. They will be removed.

Please read [CONTRIBUTING.md](CONTRIBUTING.md) before contributing.

## Important notice

This is an unofficial, independent community research project.

It is not affiliated with, endorsed by, or sponsored by Warner Bros. Games, TT Games, LEGO, or any other rights holder.

This repository does not distribute game files, copyrighted assets, executables, or proprietary source code. It does not provide or support ways to bypass copy protection.

All trademarks and intellectual property belong to their respective owners.
