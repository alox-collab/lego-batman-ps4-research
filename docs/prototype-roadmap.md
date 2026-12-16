# Prototype Roadmap

- **Opened:** 2026-12-15
- **Status:** Draft, project remains open
- **Purpose:** Keep the project moving with small, testable steps, and learn game development and PS4 programming along the way.

Labels used in this document: **[Confirmed]** is stated by a source I read, **[Reported]** comes from a project page that may be out of date, **[Hypothesis]** has not been verified, and **[To do]** is work that has not been started.

---

## Why Three Tracks

The first OrbisDesk test (see `reports/2026-12-15-feasibility-note.md`) showed that testing is currently blocked by an installer problem, and that the memory seen by programs in that environment (about 5.2 GB) is far below the game's stated minimum. These tracks keep the project useful while that is investigated:

| Track | Goal | Output |
|---|---|---|
| A. Compatibility-layer testing | Learn what the OrbisDesk environment can and cannot run | Measured test reports |
| B. Native PS4 prototypes | Learn to build and run real native programs on the console | Small working programs |
| C. PS4-budget game prototype on PC | Learn game development and optimization under PS4-like limits | A small original game |

---

## Track A: Compatibility-Layer Testing (OrbisDesk)

**Deprioritized on 2026-12-15.** OrbisDesk is no longer the primary approach (see `docs/strategy-ps4-directions.md`). The steps below are kept as a record and are only picked up again if the project decides to return to it. The first priority is Milestone M1 in Track B (P0 to P2 plus the P5 measurements).

**Current finding [Observation]:** the Microsoft x64 Visual C++ installer skips its packages in OrbisDesk, because the installer does not see a `VersionNT64` variable (details in the feasibility note).

| Step | What it verifies | Status |
|---|---|---|
| A1. Report the installer problem to the OrbisDesk project with the recorded logs | Whether the cause is confirmed or fixed | [To do] |
| A2. Retest when a new OrbisDesk version is released | Whether the problem is fixed | [To do] |
| A3. Optional: try installing the x64 packages by hand with `msiexec` (at the owner's own risk) | Whether the runtime can be installed another way | [To do] |
| A4. Baseline test: run a small game that the owner legitimately owns, and record memory use, speed and problems | What kind of programs OrbisDesk can run on this console | [To do] |

---

## Track B: Native PS4 Prototypes

**Tool: OpenOrbis PS4 Toolchain, with the community `the-drk/ps4-kit` as a base (added 2026-12-15; [Reported], docs read, not run). M1 uses its prebuilt-in-CI test packages first.**
- **[Confirmed]** It is an open-source toolchain for building PS4 homebrew without Sony's official SDK. It builds applications and libraries and can produce `.PKG` packages. Its samples include a `hello_world` template and an SDL2 sample. Host systems: Windows, Linux and macOS. It is licensed under GPLv3. (Project page and ConsoleMods wiki.)
- **[Confirmed]** The ConsoleMods wiki describes it as a jailbreak-only SDK that needs no development hardware.
- **[Reported]** The project page calls it beta. Its roadmap (as of the stored copy of the page) lists "finalized GPU rendering" as a future version item, so GPU rendering may be incomplete. This needs checking against the current documentation.
- **[To do]** Check which firmware and jailbreak setup the owner's console has, and whether it matches what the toolchain expects.

**Prototype ladder.** Each prototype is small, has a clear pass/fail test, and gets its own short report.

| Prototype | What to build | Pass test | What it teaches |
|---|---|---|---|
| P0 | Build the `hello_world` sample and run it on the console | The program starts and writes a log line | Toolchain setup, packaging, installing on the console |
| P1 | Build the SDL2 sample; fill the screen with a colour and draw a rectangle | A stable picture and a measured frame rate | The frame loop, drawing basics |
| P2 | Read controller input and move a rectangle | The rectangle follows the stick and buttons | Input handling |
| P3 | A tiny 2D brick-style puzzle or platformer with original art | Playable for 5 minutes at a steady frame rate | Game structure, collision, simple assets |
| P4 | A spinning 3D cube or simple 3D scene | Runs at a steady frame rate | 3D rendering path (check whether GPU rendering is available; fall back to software drawing if not) |
| P5 | Measure memory and frame time in P3/P4 | A written budget table | Performance budgeting on this console |

---

## Track C: PS4-Budget Game Prototype on PC

Build a small original game on a PC with a free engine, and give yourself limits similar to an 8th-generation console game, so that optimization is learned by doing.

| Step | What to do | What it teaches |
|---|---|---|
| C1. Choose the engine and set a budget | Pick a free engine (for example Godot, Unity or Unreal). Set a memory cap, a target of 1080p at 30 or 60 frames per second, and limits on polygons and texture sizes. The real PS4 limits still have to be verified (see below). | Planning with limits |
| C2. Build a small brick-style level | A single room with a character, bricks that can be collected or moved, and simple physics. Use original models and art only. | Core game development |
| C3. Profile and optimize | Measure memory and frame time, then reduce them until the budget is met. | Optimization |
| C4. Share the game logic with Track B | Write the core gameplay rules in portable C++ so the same code can run in the native PS4 prototype. | Porting skills |

**Rule for all tracks:** prototypes use only original assets and original characters. They do not use the game files, characters, logos or assets of any existing game or brand.

---

## PS4 Limits That Still Need Verification

Use measured values from the owner's console wherever possible.

| Item | Status |
|---|---|
| Memory available to a native homebrew program | [To do] measure in P0/P5 |
| Memory visible to programs in OrbisDesk | [Observation] about 5.2 GB in the logs |
| GPU features available to native homebrew (graphics API, shaders) | [To do] check the toolchain documentation and test in P4 |
| Storage speed and size limits | [To do] |

---

## Suggested Order

1. Report the installer problem (A1) and set up the toolchain (P0) in parallel.
2. Reach P2 (a controllable rectangle) before choosing a game engine for Track C.
3. Alternate between Tracks B and C, so each skill learned on PC is tried on the console.
4. Write a short report after every prototype, using the labels above.

## Sources

- OpenOrbis PS4 Toolchain project page: https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain
- ConsoleMods wiki, OpenOrbis SDK: https://consolemods.org/wiki/PS4:OpenOrbis_SDK
