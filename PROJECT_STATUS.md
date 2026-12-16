# Project Status

## General Information

- Project: LEGO Batman: Legacy of the Dark Knight
- Project Type: Independent Community Research
- Target Platform: PlayStation 4
- Research Environment: Windows 10
- Repository Visibility: Public
- Game Engine: Unreal Engine 5 (confirmed by Epic's developer interview; version not stated)
- Source Code Availability: Unknown (no access confirmed)

## Current Phase

**Phase 1 — Initial Research** (continuing)

**Direction update (2026-12-15):** OrbisDesk is no longer the primary approach. The project is studying native-port and alternative-runtime paths; see `docs/strategy-ps4-directions.md`.

**Parallel track: Prototype Track** (opened 2026-12-15, see `docs/prototype-roadmap.md`)

The project remains open and active. Next milestone: M1, a measured native PS4 baseline (see the strategy document).

## Progress

| Task | Status |
|---|---|
| GitHub repository creation | Completed |
| Project description | Completed |
| Initial README documentation | Prepared |
| Research documentation | In progress |
| Technical feasibility study | In progress (draft: `reports/2026-12-15-feasibility-note.md`) |
| Source code investigation | Pending |
| PS4 compatibility research | In progress (first OrbisDesk test: blocked by the launcher's Visual C++ runtime check) |
| OrbisDesk test runs | Closed as the primary approach (2026-12-15); results in `reports/2026-12-15-feasibility-note.md` |
| Direction study (native port, alternative runtime, independent implementation) | Drafted (2026-12-15); see `docs/strategy-ps4-directions.md` |
| Prototype roadmap | Drafted (2026-12-15); see `docs/prototype-roadmap.md` |
| Console | Original (FAT) PS4, firmware 9.00, GoldHEN 2.4b18.7 (owner statement, final; CUH number not available) |
| Feasibility evidence and authorization | `docs/feasibility-evidence-and-authorization.md`: reviewers report over 10 GB video memory use even at low presets; Denuvo is the blocker only the rights holder can remove |
| Build workflow (ps4-kit test packages) | Paused by owner decision 2026-12-16; kept as documented fallback |
| Wine-on-PS4 feasibility | `reports/2026-12-16-wine-on-ps4-feasibility.md`: PCPS4, WinePS4 and OrbisDesk reviewed from their documentation; memory (about 1 GiB reported) and D3D12 are the first measurable gaps; probes in `tools/wine-probe/` |
| Primary plan | Original game on PS4 (`docs/original-game-research-plan.md`); a new LEGO-style game is the fallback only |
| Milestone M1 (measured native PS4 baseline, via ps4-kit test packages built in GitHub Actions) | Pending |
| Community collaboration | Pending |

## Research Principles

- Make no unverified technical claims.
- Do not distribute copyrighted game files.
- Do not assume that a working port exists.
- Document sources and distinguish facts from hypotheses.
- Record limitations and unsuccessful research findings.

## Current Limitations

The availability of source code, technical documentation, and platform compatibility information has not yet been established.

## Last Updated

2026-12-15
