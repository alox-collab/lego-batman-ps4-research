# Research Plan

## Phase 1 — Project Foundation

- [x] Create the GitHub repository.
- [x] Define the research objective.
- [x] Prepare the initial project description.
- [ ] Complete repository documentation.
- [ ] Establish research guidelines.

## Phase 2 — Public Information Research

- [x] Identify official game information. (see `reports/2026-12-15-official-requirements.md`)
- [ ] Collect publicly available technical documentation.
- [x] Identify the game engine if verifiable. (Unreal Engine 5, confirmed by Epic's developer interview; exact version not stated; see `docs/strategy-ps4-directions.md`)
- [x] Research publicly documented platform requirements. (PC requirements collected; no PS4 version announced in the sources read)
- [ ] Identify relevant technical references.

## Phase 3 — Technical Feasibility

- [ ] Study the PS4 hardware architecture at a high level.
- [ ] Research documented software and development requirements.
- [ ] Identify potential compatibility limitations.
- [ ] Identify missing technical information.
- [ ] Publish a feasibility assessment.

## Phase 4 — Research Environment

- [ ] Document the Windows 10 research environment.
- [ ] Record relevant software versions.
- [ ] Organize research notes and observations.
- [ ] Establish safe and reproducible documentation practices.

## Phase 5 — Community Research

- [ ] Invite technical discussion.
- [ ] Collect reliable community references.
- [ ] Review contributions.
- [ ] Publish research updates.

## Phase 6 — Final Assessment

- [ ] Summarize confirmed findings.
- [ ] Document unresolved questions.
- [ ] Assess technical feasibility.
- [ ] Decide whether further research is justified.

(This phase stays open while the project is active. The decision above is made by the project owner, not by the current test results.)

## Phase 7 — Prototype Track (ongoing)

Details are in `docs/prototype-roadmap.md`.

- [x] Direction study: native port, alternative runtime and independent implementation compared (`docs/strategy-ps4-directions.md`).
- [ ] Milestone M1: a measured native PS4 baseline. M1a ps4-kit-test-pkg runs on the console (FW 9.00) with its log saved; M1b vulkan-test picture recorded; M1c benchmark and memory numbers in a report.
- [ ] Track A (deprioritized, 2026-12-15): report the OrbisDesk installer problem; retest only if the project decides to return to it.
- [ ] Track B: P0 — build and run the `hello_world` sample with the OpenOrbis PS4 Toolchain.
- [ ] Track B: P1 — draw a colour and a rectangle on screen (SDL2 sample).
- [ ] Track B: P2 — controller input.
- [ ] Track B: P3 — tiny 2D brick-style prototype with original art.
- [ ] Track B: P4 — simple 3D scene.
- [ ] Track B: P5 — memory and frame-time budget table.
- [ ] Track C: Choose an engine and set a PS4-like budget.
- [ ] Track C: Build and optimize a small original brick-style level.
- [ ] Track C: Share the game logic with the native prototype.

---

## Project Rule

A research milestone must not be marked as completed without supporting evidence.

All findings must be identified as confirmed facts, direct observations, or hypotheses.
