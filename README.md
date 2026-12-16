# LEGO Batman: Legacy of the Dark Knight — PS4 Research

> An independent, community research project. **Question:** can *LEGO Batman: Legacy of the Dark Knight* be made to run on an original PlayStation 4?
> **Honest status:** early research. No port exists and no compatibility result is claimed.

![Status](https://img.shields.io/badge/status-early%20research-orange)
![Target](https://img.shields.io/badge/target-PS4%20(original)%20FW%209.00-blue)
![Claims](https://img.shields.io/badge/port%20claimed-no-red)

**Jump to:** [At a glance](#at-a-glance) · [Goal](#goal) · [Where we are](#where-we-are) · [Roadmap](#roadmap) · [Documents](#documents) · [Help](#how-to-help) · [Notice](#important-notice)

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
| **Milestone M1** (measure what the console can do, using community tests) | **Pending** |

### Development Direction Update

OrbisDesk was evaluated as an initial execution environment. Due to compatibility and practical limitations, it is no longer considered the primary development approach.

The project is now investigating alternative paths toward a native PS4 port, with particular focus on execution compatibility, engine architecture, and platform-specific development.

The original objective remains unchanged: exploring the technical possibility of running LEGO Batman: Legacy of the Dark Knight on PS4.

## Roadmap

Each step has a measurable result. A failed step is recorded as a result, not hidden.

| Step | What | Evidence |
|---|---|---|
| **M0** | Console facts recorded | Done (owner statement) |
| **M1** | Community PS4 test packages run on the console | Log file and video |
| **M2** | Vulkan picture on the console | Video |
| **G3** | Memory ceiling measured on the console | Log |
| **G4** | A Windows test program of ours runs on PS4 through a small compatibility layer | Program output |
| **G6b** | A small Unreal Engine 5 project we package ourselves runs on PS4 | Video, log |
| **Contact** | Ask the rights holders about a build without copy protection, and about permission | Written reply |

The honest view in one line: the real game on this console is a very low probability, and only the rights holders could change that. Details and numbers are in the documents below.

## Documents

| Read this | If you want |
|---|---|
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
