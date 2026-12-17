# Changelog

All notable project documentation and research updates will be recorded here.

## [0.1.0] - 2026-12-14

### Added
- Initial public research repository.
- Initial project description.
- Research objectives and scope.
- Initial project roadmap.
- Initial documentation structure.

### Status
- Initial research phase.
- Source code availability unknown.
- No confirmed PS4 compatibility results.

## [0.2.0] - 2026-12-15

### Added
- Feasibility note with the first OrbisDesk test observations (`reports/`).
- Executable header review (read-only) (`reports/`).
- Official game information and PC requirements (`reports/`).
- Prototype roadmap (`docs/prototype-roadmap.md`).
- Console recorded (PS4, firmware 9.00, GoldHEN). Strategy now builds on `the-drk/ps4-kit`; M1 redefined around its test packages; mw3-recomp added to the comparison.
- Console specification finalised by the owner: original PS4, firmware 9.00, GoldHEN 2.4b18.7, CUH number unavailable.
- Engineering assessment with public evidence, evidence criteria E1 to E6, authorization table and contact timing (`docs/feasibility-evidence-and-authorization.md`); gate G6 corrected, G6b added.
- Route decision (`docs/route-decision.md`): WinePS4 primary, OrbisDesk backup.
- Steam Deck / Proton evidence report (`reports/2026-12-17-steam-deck-proton-evidence.md`); correction to the Denuvo statement in the primary plan.
- GTA IV lessons report (`reports/2026-12-17-gta4-lessons.md`): recompiled port vs Wine route, draw-call and CPU numbers, OrbisDesk probe test.
- Execution plan (primary WinePS4, backup OrbisDesk), clean install and recovery guide including the FTP-deletion warning (`docs/execution-plan.md`, `docs/clean-install-and-recovery.md`).
- Wine-on-PS4 feasibility report, probe programs (`tools/wine-probe/`); ps4-kit build workflow paused.
- Primary research plan for the original game, gated experiments G0 to G8, Claude-assisted workflow (`docs/original-game-research-plan.md`); Direction C is the fallback.
- Roadmap with success estimates, open-source and mobile-port survey, milestones M0 to M5 and owner task list (`docs/roadmap-probabilities-and-tasks.md`); console recorded as original FAT PS4.
- Direction study: native port, alternative runtime, independent implementation (`docs/strategy-ps4-directions.md`).

### Changed
- Development direction: OrbisDesk is no longer the primary approach (see README).
- Game engine recorded as Unreal Engine 5, confirmed by Epic's developer interview.

## Future Updates

Research findings, documentation improvements, and verified milestones will be added here.
